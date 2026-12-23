#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameCharacter.generated.h"

class UAbilitySystemComponent;
class UCharacterAttributeSet;
class UCharacterEquipmentInfoDataAsset;
class UCharacterStatDataAsset;
class UEquipmentActorComponent;

UCLASS()
class PROJECTHP_API AGameCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AGameCharacter();

	virtual void BeginPlay() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const { return nullptr; }

	const UCharacterAttributeSet* GetCharacterAttributeSet() const { return CharacterAttributeSet; }

	UEquipmentActorComponent* GetEquipmentActorComponent() { return EquipmentActorComponent; }
	const UEquipmentActorComponent* GetEquipmentActorComponent() const { return EquipmentActorComponent; }

	const UCharacterEquipmentInfoDataAsset* GetCharacterEquipmentInfo() const { return CharacterEquipmentInfo; }

	FVector GetActorTopLocation() const;
	FVector GetActorBottomLocation() const;

protected:
	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UCharacterStatDataAsset> CharacterStat;

	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UCharacterEquipmentInfoDataAsset> CharacterEquipmentInfo;

private:
	void InitCharacterStat();

private:
	UPROPERTY()
	TObjectPtr<UCharacterAttributeSet> CharacterAttributeSet;

	UPROPERTY()
	TObjectPtr<UEquipmentActorComponent> EquipmentActorComponent;
};
