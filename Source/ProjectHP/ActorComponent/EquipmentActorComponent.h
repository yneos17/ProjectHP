#pragma once

#include "CoreMinimal.h"
#include "ActiveGameplayEffectHandle.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "EquipmentActorComponent.generated.h"

class UCharacterEquipmentInfoDataAsset;
class UEquipmentItemDataAsset;
class UPlayerAbilitySystemComponent;
class UStaticMeshComponent;

USTRUCT()
struct FEquippedInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FGameplayTag SlotTag;

	UPROPERTY()
	TObjectPtr<const UEquipmentItemDataAsset> EquipmentItemDataAsset;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> MeshComponent;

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
	bool CheckEquippedType( const FGameplayTag& EquipmentTypeTag ) const;
	const UEquipmentItemDataAsset* FindEquipmentBySlot( const FGameplayTag& SlotTag ) const;

protected:
	virtual void InitializeComponent() override;

private:
	UPlayerAbilitySystemComponent* GetPlayerAbilitySystemComponent() const;
	const UCharacterEquipmentInfoDataAsset* GetCharacterEquipmentInfo() const;

	FEquippedInfo* FindEquippedInfo( const FGameplayTag& SlotTag );
	const FEquippedInfo* FindEquippedInfo( const FGameplayTag& SlotTag ) const;

	void Equip_AddEquipmentTypeTag( const UEquipmentItemDataAsset* EquipmentItemDataAsset );
	void Unequip_RemoveEquipmentTypeTag( const UEquipmentItemDataAsset* EquipmentItemDataAsset );

	void Equip_ApplyStatEffect( FEquippedInfo& EquippedInfo );
	void Unequip_RemoveStatEffect( FEquippedInfo& EquippedInfo );

	void Equip_AttachEquipmentMesh( FEquippedInfo& EquippedInfo );
	void DestroyEquipmentMesh( FEquippedInfo& EquippedInfo );

private:
	UPROPERTY( Transient )
	TArray<FEquippedInfo> EquippedInfoList;
};
