#include "EditorPlayerCharacterController.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "ProjectHP/Camera/PlayerCameraModeManager.h"
#include "Engine/HitResult.h"
#include "CollisionQueryParams.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputActionValue.h"
#include "ProjectHP/Character/PlayerCharacter.h"
#include "ProjectHP/Character/InputConfigDataAsset.h"
#include "ProjectHP/Item/EquipmentItemDataAsset.h"
#include "ProjectHP/Base/NativeInputTag.h"

void AEditorPlayerCharacterController::BeginPlay()
{
	Super::BeginPlay();

	ULocalPlayer* MyLocalPlayer = GetLocalPlayer();
	if( MyLocalPlayer == nullptr )
		return;

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = MyLocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if( InputSubsystem == nullptr )
		return;

	MJ_ASSERT_DEV( "김민진", EditorInputMappingContext != nullptr, "EditorInputMappingContext가 nullptr입니다." );
	InputSubsystem->AddMappingContext( EditorInputMappingContext, UGlobalVariable::Get()->Input_EditorMappingContextPriority );
}

void AEditorPlayerCharacterController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>( InputComponent );
	if( EnhancedInputComponent == nullptr )
		return;

	if( EditorInputConfig != nullptr )
	{
		for( const FInputActionTagMapping& Mapping : EditorInputConfig->InputMappingList )
		{
			if( Mapping.InputTag == TAG_Input_Editor_Native_Test01 )
			{
				EnhancedInputComponent->BindAction( Mapping.InputAction, ETriggerEvent::Started, this, &AEditorPlayerCharacterController::HandleTestKey01Input );
			}
		}
	}
}

void AEditorPlayerCharacterController::DebugDraw( const FString& CategoryName )
{
	if( CategoryName == TEXT( "PlayerCamera" ) )
	{
		APlayerCameraModeManager* PlayerCameraModeManager = Cast<APlayerCameraModeManager>( PlayerCameraManager );
		PlayerCameraModeManager->ToggleDebugDrawSwitch();
	}
}

void AEditorPlayerCharacterController::HandleTestKey01Input( const FInputActionValue& Value )
{
	APlayerCharacter* PlayerCharacter = GetPawn<APlayerCharacter>();
	if( PlayerCharacter == nullptr )
		return;

	const FSoftObjectPath TestEquipmentPath( TEXT( "/Game/GameData/Item/Equipment/Weapon/TwoHandSword/TwoHandSword_01.TwoHandSword_01" ) );
	const UEquipmentItemDataAsset* EquipmentItemDataAsset = Cast<UEquipmentItemDataAsset>( TestEquipmentPath.TryLoad() );
	if( EquipmentItemDataAsset == nullptr )
		return;

	EquipmentItemDataAsset->UseItem( PlayerCharacter );
}
