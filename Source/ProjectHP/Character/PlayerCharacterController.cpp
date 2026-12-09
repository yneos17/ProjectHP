#include "Character/PlayerCharacterController.h"
#include "Character/PlayerCharacter.h"
#include "Character/InputConfigDataAsset.h"
#include "PlayerAbilitySystemComponent.h"
#include "Camera/PlayerCameraModeManager.h"
#include "GameFramework/Character.h"
#include "Components/InputComponent.h"
#include "TimerManager.h"
#include "CollisionQueryParams.h"
#include "Engine/OverlapResult.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"

APlayerCharacterController::APlayerCharacterController()
{
	PlayerCameraManagerClass = APlayerCameraModeManager::StaticClass();
}

void APlayerCharacterController::BeginPlay()
{
	Super::BeginPlay();

	ULocalPlayer* MyLocalPlayer = GetLocalPlayer();
	if( MyLocalPlayer == nullptr )
		return;

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = MyLocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if( InputSubsystem == nullptr )
		return;

	MJ_ASSERT_DEV( "김민진", CommonInputMappingContext != nullptr, "CommonInputMappingContext가 nullptr입니다." );
	InputSubsystem->AddMappingContext( CommonInputMappingContext, UGlobalVariable::Get()->Input_DefaultMappingContextPriority );

	MJ_ASSERT_DEV( "김민진", CombinationInputMappingContext != nullptr, "CombinationInputMappingContext가 nullptr입니다." );
	InputSubsystem->AddMappingContext( CombinationInputMappingContext, UGlobalVariable::Get()->Input_CombinationMappingContextPriority );
}

void APlayerCharacterController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>( InputComponent );

	if( CommonInputConfig )
	{
		for( const FInputActionTagMapping& Mapping : CommonInputConfig->InputMappingList )
		{
			if( Mapping.InputTag == TAG_Input_Native_Move )
			{
				EnhancedInputComponent->BindAction( Mapping.InputAction, ETriggerEvent::Triggered, this, &APlayerCharacterController::HandleMoveInput );
			}
			else if( Mapping.InputTag == TAG_Input_Native_Jump )
			{
				//MJTODO Action으로 옮기기
				EnhancedInputComponent->BindAction( Mapping.InputAction, ETriggerEvent::Started, this, &APlayerCharacterController::HandleJumpStart );
				EnhancedInputComponent->BindAction( Mapping.InputAction, ETriggerEvent::Completed, this, &APlayerCharacterController::HandleJumpStop );
			}
			else if( Mapping.InputTag == TAG_Input_Native_CameraRotate )
			{
				EnhancedInputComponent->BindAction( Mapping.InputAction, ETriggerEvent::Triggered, this, &APlayerCharacterController::HandleCameraRotateInput );
			}
			else if( Mapping.InputTag == TAG_Input_Native_CameraZoom )
			{
				EnhancedInputComponent->BindAction( Mapping.InputAction, ETriggerEvent::Triggered, this, &APlayerCharacterController::HandleCameraZoomInput );
			}
			//else if( Mapping.InputTag == TAG_Input_Native_CameraLockOn )
			//{
			//    EnhancedInputComponent->BindAction( Mapping.InputAction, ETriggerEvent::Triggered, this, &APlayerCharacterController::HandleAbilityInputReleased, Mapping.InputTag );
			//}
		}
	}
}

void APlayerCharacterController::OnPossess( APawn* InPawn )
{
	Super::OnPossess( InPawn );
	ApplyCharacterDefaultCameraPreset( InPawn );
}

void APlayerCharacterController::SetPawn( APawn* InPawn )
{
	Super::SetPawn( InPawn );
	ApplyCharacterDefaultCameraPreset( InPawn );
}

void APlayerCharacterController::PostProcessInput( const float DeltaTime, const bool bGamePaused )
{
	if( UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = GetPlayerAbilitySystemComponent() )
		PlayerAbilitySystemComponent->ProcessAbilityInput( bGamePaused );

	Super::PostProcessInput( DeltaTime, bGamePaused );
}

UPlayerAbilitySystemComponent* APlayerCharacterController::GetPlayerAbilitySystemComponent() const
{
	const APlayerCharacter* PlayerCharacter = GetPawn<APlayerCharacter>();
	return PlayerCharacter != nullptr ? PlayerCharacter->GetPlayerAbilitySystemComponent() : nullptr;
}

void APlayerCharacterController::UpdateRotation( float DeltaTime )
{
	if( APlayerCameraModeManager* PlayerCameraModeManager = Cast<APlayerCameraModeManager>( PlayerCameraManager ) )
	{
		PlayerCameraModeManager->ApplyDeltaRotation( RotationInput );
		ControlRotation = PlayerCameraModeManager->GetCameraRotation();
	}

	Super::UpdateRotation( DeltaTime );
}

void APlayerCharacterController::HandleMoveInput( const FInputActionValue& Value )
{
	ACharacter* MyCharacter = GetCharacter();
	if( MyCharacter == nullptr )
		return;

	const UPlayerAbilitySystemComponent* AbilitySystemComponent = GetPlayerAbilitySystemComponent();
	if( AbilitySystemComponent && AbilitySystemComponent->HasMatchingGameplayTag( TAG_State_MoveBlock ) )
		return;

	const FVector2D MoveValue = Value.Get<FVector2D>();
	const FRotator ControlRotator = GetControlRotation();
	const FVector ForwardVector = FMathSub::GetForwardVector( FRotator( 0.0f, ControlRotator.Yaw, ControlRotator.Roll ) );
	const FVector RightVector = FMathSub::GetRightVector( FRotator( 0.0f, ControlRotator.Yaw, 0.0f ) );

	MyCharacter->AddMovementInput( ForwardVector, MoveValue.Y );
	MyCharacter->AddMovementInput( RightVector, MoveValue.X );
}

void APlayerCharacterController::HandleJumpStart( const FInputActionValue& Value )
{
	ACharacter* MyCharacter = GetCharacter();
	if( MyCharacter == nullptr )
		return;

	const UPlayerAbilitySystemComponent* AbilitySystemComponent = GetPlayerAbilitySystemComponent();
	if( AbilitySystemComponent && AbilitySystemComponent->HasMatchingGameplayTag( TAG_State_MoveBlock ) )
		return;

	MyCharacter->Jump();
}

void APlayerCharacterController::HandleJumpStop( const FInputActionValue& Value )
{
	ACharacter* MyCharacter = GetCharacter();
	if( MyCharacter == nullptr )
		return;

	const UPlayerAbilitySystemComponent* AbilitySystemComponent = GetPlayerAbilitySystemComponent();
	if( AbilitySystemComponent && AbilitySystemComponent->HasMatchingGameplayTag( TAG_State_MoveBlock ) )
		return;

	MyCharacter->StopJumping();
}

void APlayerCharacterController::HandleCameraRotateInput( const FInputActionValue& Value )
{
	ACharacter* MyCharacter = GetCharacter();
	if( MyCharacter == nullptr )
		return;

	const FVector2D RotateValue = Value.Get<FVector2D>();

	MyCharacter->AddControllerYawInput( RotateValue.X );
	MyCharacter->AddControllerPitchInput( -RotateValue.Y );
}

void APlayerCharacterController::HandleCameraZoomInput( const FInputActionValue& Value )
{
	APlayerCameraModeManager* PlayerCameraModeManager = Cast<APlayerCameraModeManager>( PlayerCameraManager );
	if( PlayerCameraModeManager == nullptr )
		return;

	const float WheelDelta = Value.Get<float>();
	PlayerCameraModeManager->ApplyZoom( WheelDelta );
}

void APlayerCharacterController::ApplyCharacterDefaultCameraPreset( APawn* InPawn )
{
	APlayerCameraModeManager* PlayerCameraModeManager = Cast<APlayerCameraModeManager>( PlayerCameraManager );
	if( PlayerCameraModeManager == nullptr )
		return;

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>( InPawn );
	if( PlayerCharacter == nullptr )
		return;

	PlayerCameraModeManager->SetPlayerCameraPreset( EPlayerCameraPriority::CharacterDefault, PlayerCharacter->GetDefaultCameraPreset(), FObjectKey( InPawn ) );
}

//void APlayerCharacterController::ToggleLockOn()
//{
//    APlayerCameraModeManager* PlayerCameraModeManager = Cast<APlayerCameraModeManager>( PlayerCameraManager );
//    if( PlayerCameraModeManager == nullptr )
//        return;
//
//    bTargetLockOn = !bTargetLockOn;
//
//    if( bTargetLockOn )
//    {
//        TSortedArray<FObjectKey> TargetActorKeyList;
//        TargetActorKeyList.Push( TargetComponent->GetTargetActorKey() );
//        PlayerCameraModeManager->SetPlayerCameraPreset( EPlayerCameraPriority::System, LockOnCameraPreset, FObjectKey( this ), TargetActorKeyList );
//    }
//    else
//    {
//        PlayerCameraModeManager->ClearPlayerCameraPreset( EPlayerCameraPriority::System );
//    }
//}