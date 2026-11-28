#pragma once

#include "CoreMinimal.h"
#include "GameCharacter.h"
#include "GameplayTagContainer.h"
#include "GameplayAbilitySpecHandle.h"
#include "PlayerCharacter.generated.h"

class UTargetActorComponent;
class UPlayerCameraPreset;
class UInputMappingContext;
class UActionAbilitySetDataAsset;

struct FGameplayTag;

UCLASS()
class PROJECTHP_API APlayerCharacter : public AGameCharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

public:
	virtual void Tick( float DeltaTime ) override;
	virtual void SetupPlayerInputComponent( class UInputComponent* PlayerInputComponent ) override;
	virtual void BeginPlay() override;
	virtual void PossessedBy( AController* NewController ) override;
	virtual void UnPossessed() override;
	virtual void OnRep_PlayerState() override;

	UTargetActorComponent* GetTargetActorComponent() { return TargetActorComponent; }
	const UTargetActorComponent* GetTargetActorComponent() const { return TargetActorComponent; }

	void ToggleLockOn(); // MJTODO Test

	UFUNCTION( BlueprintCallable )
	UPlayerCameraPreset* GetDefaultCameraPreset() const { return DefaultCameraPreset; }

private:
	void InitializeAbilitySystem();

protected:
	UPROPERTY( EditDefaultsOnly, BlueprintReadWrite )
	TObjectPtr<UPlayerCameraPreset> DefaultCameraPreset;

	UPROPERTY( EditDefaultsOnly, BlueprintReadWrite )
	TObjectPtr<UPlayerCameraPreset> LockOnCameraPreset; // MJTODO Test

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly, Category = "Input" )
	TObjectPtr<const UInputMappingContext> DefaultInputMappingContext;

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly, Category = "Ability" )
	TObjectPtr<const UActionAbilitySetDataAsset> AbilitySet;

private:
	UPROPERTY()
	TObjectPtr<UTargetActorComponent> TargetActorComponent;

	TArray<FGameplayAbilitySpecHandle> GrantedAbilitySpecHandles;
};
