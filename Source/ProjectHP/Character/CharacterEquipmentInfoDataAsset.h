#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "CharacterEquipmentInfoDataAsset.generated.h"

UCLASS()
class PROJECTHP_API UCharacterEquipmentInfoDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY( EditDefaultsOnly, meta = ( Categories = "Equipment.Slot" ) )
	TArray<FGameplayTag> SlotTagList;

	UPROPERTY( EditDefaultsOnly, meta = ( Categories = "Equipment.Type" ) )
	TArray<FGameplayTag> UsableEquipmentTypeList;
};
