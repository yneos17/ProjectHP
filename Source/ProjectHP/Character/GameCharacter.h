#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameCharacter.generated.h"

class UAbilitySystemComponent;
class UAttackActorComponent;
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

	UAttackActorComponent* GetAttackActorComponent() { return AttackActorComponent; }
	const UAttackActorComponent* GetAttackActorComponent() const { return AttackActorComponent; }

	UEquipmentActorComponent* GetEquipmentActorComponent() { return EquipmentActorComponent; }
	const UEquipmentActorComponent* GetEquipmentActorComponent() const { return EquipmentActorComponent; }

	const UCharacterEquipmentInfoDataAsset* GetCharacterEquipmentInfo() const { return CharacterEquipmentInfo; }

	void AttackReact( AGameCharacter* TargetCharacter, const float DamageRate );

	FVector GetActorTopLocation() const;
	FVector GetActorBottomLocation() const;

protected:
	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UCharacterStatDataAsset> CharacterStat;

	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UCharacterEquipmentInfoDataAsset> CharacterEquipmentInfo;

private:
	void InitCharacterStat();
	void AttackReact_ApplyDamage( AGameCharacter* TargetCharacter, const float DamageRate );

private:
	UPROPERTY()
	TObjectPtr<UCharacterAttributeSet> CharacterAttributeSet;

	UPROPERTY()
	TObjectPtr<UAttackActorComponent> AttackActorComponent;

	UPROPERTY()
	TObjectPtr<UEquipmentActorComponent> EquipmentActorComponent;
};
