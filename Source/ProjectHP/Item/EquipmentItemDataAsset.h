#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"
#include "Item/ItemDataAsset.h"
#include "EquipmentItemDataAsset.generated.h"

class UAttackPartInfoDataAsset;
class UStaticMesh;

UCLASS()
class PROJECTHP_API UEquipmentStatGameplayEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UEquipmentStatGameplayEffect();

	static FName GetSetByCallerName( const FGameplayAttribute& Attribute );

private:
	void AddStatModifier( const FGameplayAttribute& Attribute );
};

USTRUCT()
struct FEquipmentStat
{
	GENERATED_BODY()

	UPROPERTY( EditDefaultsOnly )
	FGameplayAttribute Attribute;

	UPROPERTY( EditDefaultsOnly )
	float Value = 0.0f;
};

USTRUCT()
struct FEquipmentMeshInfo
{
	GENERATED_BODY()

	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<UStaticMesh> StaticMesh;

	UPROPERTY( EditDefaultsOnly )
	FName AttachSocketName;
};

UCLASS()
class PROJECTHP_API UEquipmentItemTypeInfoDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY( EditDefaultsOnly, meta = ( Categories = "Equipment.Type" ) )
	FGameplayTag EquipmentTypeTag;

	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UAttackPartInfoDataAsset> AttackPartInfo;
};

UCLASS()
class PROJECTHP_API UEquipmentItemDataAsset : public UItemDataAsset
{
	GENERATED_BODY()

public:
	virtual bool UseItem( APlayerCharacter* PlayerCharacter ) const override;

	UPROPERTY( EditDefaultsOnly, meta = ( Categories = "Equipment.Slot" ) )
	FGameplayTag EquipSlotTag;

	UPROPERTY( EditDefaultsOnly )
	TObjectPtr<const UEquipmentItemTypeInfoDataAsset> EquipmentItemTypeInfo;

	UPROPERTY( EditDefaultsOnly )
	FEquipmentMeshInfo MeshInfo;

	UPROPERTY( EditDefaultsOnly )
	TArray<FEquipmentStat> StatList;
};
