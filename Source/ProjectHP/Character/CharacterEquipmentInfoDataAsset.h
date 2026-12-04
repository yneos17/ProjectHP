#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameCommon/TypedGameplayTag.h"
#include "CharacterEquipmentInfoDataAsset.generated.h"

UCLASS()
class PROJECTHP_API UCharacterEquipmentInfoDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY( EditDefaultsOnly )
	TArray<FEquipSlotTag> SlotTagList;

	UPROPERTY( EditDefaultsOnly )
	TArray<FEquipmentTypeTag> UsableEquipmentTypeList;
};
