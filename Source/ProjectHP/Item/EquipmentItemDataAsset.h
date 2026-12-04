#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "GameplayEffect.h"
#include "GameCommon/TypedGameplayTag.h"
#include "Item/ItemDataAsset.h"
#include "EquipmentItemDataAsset.generated.h"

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

USTRUCT( BlueprintType )
struct FEquipmentActorInfo
{
	GENERATED_BODY()

	UPROPERTY( EditDefaultsOnly )
	TSubclassOf<AActor> ActorClass;

	UPROPERTY( EditDefaultsOnly )
	FName AttachSocketName;

	UPROPERTY( EditDefaultsOnly )
	FTransform AttachTransform;
};

UCLASS()
class PROJECTHP_API UEquipmentItemDataAsset : public UItemDataAsset
{
	GENERATED_BODY()

public:
	virtual bool UseItem( APlayerCharacter* PlayerCharacter ) const override;

	UPROPERTY( EditDefaultsOnly )
	FEquipSlotTag MainSlotTag;

	UPROPERTY( EditDefaultsOnly )
	FEquipmentTypeTag EquipmentTypeTag;

	UPROPERTY( EditDefaultsOnly )
	FEquipmentActorInfo ActorInfo;

	UPROPERTY( EditDefaultsOnly )
	TArray<FEquipmentStat> StatList;
};
