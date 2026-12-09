#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagContainer.h"
#include "PlayerCharacterController.generated.h"

struct FInputActionValue;
class UInputConfigDataAsset;
class UInputMappingContext;
class UPlayerAbilitySystemComponent;

UCLASS()
class PROJECTHP_API APlayerCharacterController : public APlayerController
{
	GENERATED_BODY()

public:
	APlayerCharacterController();
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	virtual void OnPossess( APawn* InPawn ) override;
	virtual void SetPawn( APawn* InPawn ) override;
	virtual void PostProcessInput( const float DeltaTime, const bool bGamePaused ) override;

	virtual void UpdateRotation( float DeltaTime ) override;

	UPlayerAbilitySystemComponent* GetPlayerAbilitySystemComponent() const;

	void HandleMoveInput( const FInputActionValue& Value );
	void HandleJumpStart( const FInputActionValue& Value );
	void HandleJumpStop( const FInputActionValue& Value );
	void HandleCameraRotateInput( const FInputActionValue& Value );
	void HandleCameraZoomInput( const FInputActionValue& Value );

protected:
	const UInputConfigDataAsset* GetCommonInputConfig() const { return CommonInputConfig; }

private:
	void ApplyCharacterDefaultCameraPreset( APawn* InPawn );

private:
	UPROPERTY( EditDefaultsOnly, Category = "Input" )
	TObjectPtr<const UInputMappingContext> CommonInputMappingContext;

	UPROPERTY( EditDefaultsOnly, Category = "Input" )
	TObjectPtr<const UInputConfigDataAsset> CommonInputConfig;

	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UInputMappingContext> CombinationInputMappingContext;
};
