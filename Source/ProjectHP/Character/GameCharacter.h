#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameCharacter.generated.h"

class UAbilitySystemComponent;
class UCharacterEquipmentInfoDataAsset;
class UEquipmentActorComponent;

UCLASS()
class PROJECTHP_API AGameCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AGameCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const { return nullptr; }

	UEquipmentActorComponent* GetEquipmentActorComponent() { return EquipmentActorComponent; }
	const UEquipmentActorComponent* GetEquipmentActorComponent() const { return EquipmentActorComponent; }

	const UCharacterEquipmentInfoDataAsset* GetCharacterEquipmentInfo() const { return CharacterEquipmentInfo; }

	FVector GetActorTopLocation() const;
	FVector GetActorBottomLocation() const;

protected:
	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UCharacterEquipmentInfoDataAsset> CharacterEquipmentInfo;

private:
	UPROPERTY()
	TObjectPtr<UEquipmentActorComponent> EquipmentActorComponent;
};
