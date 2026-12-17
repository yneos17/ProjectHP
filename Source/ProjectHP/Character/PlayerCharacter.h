#pragma once

#include "CoreMinimal.h"
#include "GameCharacter.h"
#include "GameplayTagContainer.h"
#include "PlayerCharacter.generated.h"

class UPlayerCameraPreset;
class UInputMappingContext;
class UInputConfigDataAsset;
class UActionAbilityBranchSetInfo;
class UCharacterEquipmentInfoDataAsset;

class UTargetActorComponent;
class UPlayerAbilitySystemComponent;
class UCharacterAttributeSet;
class UEquipmentActorComponent;
class UPlayerInputActorComponent;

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

	UPlayerAbilitySystemComponent* GetPlayerAbilitySystemComponent() const { return PlayerAbilitySystemComponent; }
	const UCharacterAttributeSet* GetCharacterAttributeSet() const { return CharacterAttributeSet; }

	UTargetActorComponent* GetTargetActorComponent() { return TargetActorComponent; }
	const UTargetActorComponent* GetTargetActorComponent() const { return TargetActorComponent; }

	UEquipmentActorComponent* GetEquipmentActorComponent() { return EquipmentActorComponent; }
	const UEquipmentActorComponent* GetEquipmentActorComponent() const { return EquipmentActorComponent; }

	UPlayerInputActorComponent* GetPlayerInputActorComponent() { return PlayerInputActorComponent; }
	const UPlayerInputActorComponent* GetPlayerInputActorComponent() const { return PlayerInputActorComponent; }

	void PostBranchAction();

	const UCharacterEquipmentInfoDataAsset* GetCharacterEquipmentInfo() const { return CharacterEquipmentInfo; }

	void ToggleLockOn(); // MJTODO Test

	UFUNCTION( BlueprintCallable )
	UPlayerCameraPreset* GetDefaultCameraPreset() const { return DefaultCameraPreset; }

protected:
	UPROPERTY( EditDefaultsOnly, BlueprintReadWrite )
	TObjectPtr<UPlayerCameraPreset> DefaultCameraPreset;

	UPROPERTY( EditDefaultsOnly, BlueprintReadWrite )
	TObjectPtr<UPlayerCameraPreset> LockOnCameraPreset; // MJTODO Test

	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly, Category = "Input" )
	TObjectPtr<const UInputMappingContext> InputMappingContext;

	UPROPERTY( EditDefaultsOnly, Category = "Input" )
	TObjectPtr<const UInputConfigDataAsset> InputConfig;

	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UActionAbilityBranchSetInfo> DefaultBranchSetInfo;

	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UCharacterEquipmentInfoDataAsset> CharacterEquipmentInfo;

private:
	void HandlePressedAbilityInput( FGameplayTag InputTag );

private:
	UPROPERTY()
	TObjectPtr<UCharacterAttributeSet> CharacterAttributeSet;

	UPROPERTY()
	TObjectPtr<UPlayerInputActorComponent> PlayerInputActorComponent;

	UPROPERTY()
	TObjectPtr<UPlayerAbilitySystemComponent> PlayerAbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UTargetActorComponent> TargetActorComponent;

	UPROPERTY()
	TObjectPtr<UEquipmentActorComponent> EquipmentActorComponent;
};
