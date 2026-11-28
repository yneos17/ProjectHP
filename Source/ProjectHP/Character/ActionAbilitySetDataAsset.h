#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GameplayEffectTypes.h"
#include "ActionAbilitySetDataAsset.generated.h"

class UGameplayAbility_Action;

USTRUCT( BlueprintType )
struct FActionAbilityInfo
{
	GENERATED_BODY()

	UPROPERTY( EditDefaultsOnly )
	FGameplayTag InputTag;

	UPROPERTY( EditDefaultsOnly )
	TSubclassOf<UGameplayAbility_Action> ActionAbility;
};

UCLASS()
class UActionAbilitySetDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY( EditDefaultsOnly )
	TArray<FActionAbilityInfo> ActionAbilityInfoList;
};
