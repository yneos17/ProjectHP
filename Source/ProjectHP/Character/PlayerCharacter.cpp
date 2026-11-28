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
#include "Character/PlayerInputConfigDataAsset.h"
#include "Character/HPPlayerState.h"
#include "ActorComponent/TargetActorComponent.h"
#include "ActorComponent/PlayerAbilitySystemComponent.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	TargetActorComponent = CreateDefaultSubobject<UTargetActorComponent>( TEXT( "TargetActorComponent" ) );
	if( TargetActorComponent )
	{
		TargetActorComponent->PrimaryComponentTick.bCanEverTick = true;
		TargetActorComponent->PrimaryComponentTick.bStartWithTickEnabled = true;
	}
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick( DeltaTime );
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent( PlayerInputComponent );
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = Cast<APlayerController>( GetController() );
	if( PlayerController == nullptr )
		return;

	ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();
	if( LocalPlayer == nullptr )
		return;

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if( InputSubsystem == nullptr )
		return;

	MJ_ASSERT_DEV( "김민진", DefaultInputMappingContext != nullptr, "DefaultInputMappingContext가 nullptr입니다." );
	InputSubsystem->AddMappingContext( DefaultInputMappingContext, 0 );
}

void APlayerCharacter::PossessedBy( AController* NewController )
{
	Super::PossessedBy( NewController );

	InitializeAbilitySystem();

	if( AHPPlayerState* HPPlayerState = GetPlayerState<AHPPlayerState>() )
		GrantedAbilitySpecHandles = HPPlayerState->GetPlayerAbilitySystemComponent()->RegisterAbilitySet( AbilitySet );
}

void APlayerCharacter::UnPossessed()
{
	if( AHPPlayerState* HPPlayerState = GetPlayerState<AHPPlayerState>() )
		HPPlayerState->GetPlayerAbilitySystemComponent()->RemoveAbilitiyList( GrantedAbilitySpecHandles );

	GrantedAbilitySpecHandles.Reset();

	Super::UnPossessed();
}

void APlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	InitializeAbilitySystem();
}

void APlayerCharacter::InitializeAbilitySystem()
{
	if( AHPPlayerState* HPPlayerState = GetPlayerState<AHPPlayerState>() )
		HPPlayerState->GetPlayerAbilitySystemComponent()->InitAbilityActorInfo( HPPlayerState, this );
}