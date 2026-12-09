#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "InputConfigDataAsset.generated.h"

class UInputAction;

USTRUCT(BlueprintType)
struct FInputActionTagMapping
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly)
    TObjectPtr<const UInputAction> InputAction = nullptr;

    UPROPERTY(EditDefaultsOnly, meta = (Categories = "Ability,Input"))
    FGameplayTag InputTag;
};

UCLASS()
class PROJECTHP_API UInputConfigDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly)
    TArray<FInputActionTagMapping> InputMappingList;
};