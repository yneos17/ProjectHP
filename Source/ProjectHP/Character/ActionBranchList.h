#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "ActionBranchList.generated.h"

class UCondition;
class UGameplayAbility_Action;
class UActionAbilityBranchSetInfo;
class APlayerCharacter;

USTRUCT( BlueprintType )
struct FActionAbilityBranchInfo
{
	GENERATED_BODY()

	bool CheckBranchable( const APlayerCharacter* PlayerCharacter ) const;

	UPROPERTY( EditDefaultsOnly )
	FGameplayTag InputTag;

	UPROPERTY( EditDefaultsOnly, Instanced )
	TObjectPtr<UCondition> Condition;

	UPROPERTY( EditDefaultsOnly )
	TSubclassOf<UGameplayAbility_Action> NextActionAbility;
};

UCLASS()
class PROJECTHP_API UActionAbilityBranchSetInfo : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY( EditDefaultsOnly )
	TArray<FActionAbilityBranchInfo> BranchInfoList;
};

USTRUCT()
struct PROJECTHP_API FActionBranchList
{
	GENERATED_BODY()

	TSubclassOf<UGameplayAbility_Action> FindBranchActionAbility( const APlayerCharacter* PlayerCharacter ) const;

	UPROPERTY( EditDefaultsOnly )
	TArray<FActionAbilityBranchInfo> BranchInfoList;

	UPROPERTY( EditDefaultsOnly )
	TArray<TObjectPtr<const UActionAbilityBranchSetInfo>> BranchSetInfoList;
};
