#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "TypedGameplayTag.generated.h"

USTRUCT()
struct FEquipSlotTag : public FGameplayTag
{
	GENERATED_BODY()

	FEquipSlotTag() {}
	explicit FEquipSlotTag( const FGameplayTag& GameplayTag ) : FGameplayTag( GameplayTag ) {}
};

template<>
struct TStructOpsTypeTraits<FEquipSlotTag> : public TStructOpsTypeTraits<FGameplayTag>
{
};

USTRUCT()
struct FEquipmentTypeTag : public FGameplayTag
{
	GENERATED_BODY()

	FEquipmentTypeTag() {}
	explicit FEquipmentTypeTag( const FGameplayTag& GameplayTag ) : FGameplayTag( GameplayTag ) {}
};

template<>
struct TStructOpsTypeTraits<FEquipmentTypeTag> : public TStructOpsTypeTraits<FGameplayTag>
{
};
