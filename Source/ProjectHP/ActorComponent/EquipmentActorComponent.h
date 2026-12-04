#pragma once

#include "CoreMinimal.h"
#include "ActiveGameplayEffectHandle.h"
#include "Components/ActorComponent.h"
#include "GameCommon/TypedGameplayTag.h"
#include "EquipmentActorComponent.generated.h"

class UCharacterEquipmentInfoDataAsset;
class UEquipmentItemDataAsset;
class UPlayerAbilitySystemComponent;

USTRUCT()
struct FEquippedInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FEquipSlotTag SlotTag;

	UPROPERTY()
	TObjectPtr<const UEquipmentItemDataAsset> EquipmentItemDataAsset;

	UPROPERTY()
	TObjectPtr<AActor> SpawnedActor;

	FActiveGameplayEffectHandle StatEffectHandle;
};

UCLASS()
class PROJECTHP_API UEquipmentActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEquipmentActorComponent();

	bool Equip( const UEquipmentItemDataAsset* EquipmentItemDataAsset );
	bool Unequip( const UEquipmentItemDataAsset* EquipmentItemDataAsset );
	bool CheckEquipable( const UEquipmentItemDataAsset* EquipmentItemDataAsset ) const;
	const UEquipmentItemDataAsset* FindEquipmentBySlot( const FEquipSlotTag& SlotTag ) const;

protected:
	virtual void InitializeComponent() override;
	virtual void EndPlay( const EEndPlayReason::Type EndPlayReason ) override;

private:
	UPlayerAbilitySystemComponent* GetPlayerAbilitySystemComponent() const;
	const UCharacterEquipmentInfoDataAsset* GetCharacterEquipmentInfo() const;

	FEquippedInfo* FindEquippedInfo( const FEquipSlotTag& SlotTag );
	const FEquippedInfo* FindEquippedInfo( const FEquipSlotTag& SlotTag ) const;

	void Equip_AddEquipmentTypeTag( const UEquipmentItemDataAsset* EquipmentItemDataAsset );
	void Unequip_RemoveEquipmentTypeTag( const UEquipmentItemDataAsset* EquipmentItemDataAsset );

	void Equip_ApplyStatEffect( FEquippedInfo& EquippedInfo );
	void Unequip_RemoveStatEffect( FEquippedInfo& EquippedInfo );

	void Equip_SpawnEquipmentActor( FEquippedInfo& EquippedInfo );
	void DestroyEquipmentActor( FEquippedInfo& EquippedInfo );

private:
	UPROPERTY( Transient )
	TArray<FEquippedInfo> EquippedInfoList;
};
