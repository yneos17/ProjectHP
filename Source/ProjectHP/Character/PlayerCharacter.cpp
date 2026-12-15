#include "PlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/BlendSpace.h"
#include "Animation/AnimClassInterface.h"
#include "Animation/AnimSequence.h"

#include "Camera/PlayerCameraModeManager.h"
#include "Character/PlayerCharacterController.h"
#include "Character/InputConfigDataAsset.h"
#include "ActorComponent/TargetActorComponent.h"
#include "ActorComponent/EquipmentActorComponent.h"
#include "ActorComponent/PlayerAbilitySystemComponent.h"
#include "ActorComponent/CharacterConditionActorComponent.h"
#include "Character/CharacterAttributeSet.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	CharacterAttributeSet = CreateDefaultSubobject<UCharacterAttributeSet>( TEXT( "CharacterAttributeSet" ) );

	CharacterConditionActorComponent = CreateDefaultSubobject<UCharacterConditionActorComponent>( TEXT( "CharacterConditionActorComponent" ) );
	PlayerAbilitySystemComponent = CreateDefaultSubobject<UPlayerAbilitySystemComponent>( TEXT( "PlayerAbilitySystemComponent" ) );
	TargetActorComponent = CreateDefaultSubobject<UTargetActorComponent>( TEXT( "TargetActorComponent" ) );
	EquipmentActorComponent = CreateDefaultSubobject<UEquipmentActorComponent>( TEXT( "EquipmentActorComponent" ) );
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick( DeltaTime );
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent( PlayerInputComponent );

	if( InputConfig == nullptr )
		return;

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>( PlayerInputComponent );
	if( EnhancedInputComponent == nullptr )
		return;

	for( const FInputActionTagMapping& Mapping : InputConfig->InputMappingList )
		EnhancedInputComponent->BindAction( Mapping.InputAction, ETriggerEvent::Started, this, &APlayerCharacter::HandlePressedAbilityInput, Mapping.InputTag );
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	PlayerAbilitySystemComponent->RegisterAbilitySet( AbilitySet );

	APlayerController* PlayerController = Cast<APlayerController>( GetController() );
	if( PlayerController == nullptr )
		return;

	ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();
	if( LocalPlayer == nullptr )
		return;

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if( InputSubsystem == nullptr )
		return;

	MJ_ASSERT_DEV( "김민진", InputMappingContext != nullptr, "InputMappingContext가 nullptr입니다." );
	InputSubsystem->AddMappingContext( InputMappingContext, UGlobalVariable::Get()->Input_CharacterMappingContextPriority );
}

void APlayerCharacter::PossessedBy( AController* NewController )
{
	Super::PossessedBy( NewController );

	PlayerAbilitySystemComponent->RefreshAbilityActorInfo();
}

void APlayerCharacter::UnPossessed()
{
	Super::UnPossessed();

	PlayerAbilitySystemComponent->RefreshAbilityActorInfo();
}

void APlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	PlayerAbilitySystemComponent->RefreshAbilityActorInfo();
}

void APlayerCharacter::HandlePressedAbilityInput( FGameplayTag InputTag )
{
	CharacterConditionActorComponent->PressedAbilityInputTag( InputTag );
}

void APlayerCharacter::PostBranchAction()
{
	CharacterConditionActorComponent->PostBranchAction();
}