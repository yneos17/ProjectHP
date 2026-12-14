#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GameplayAbility_Action.generated.h"

class UAnimMontage;
class UGameplayAbility_Action;

USTRUCT( BlueprintType )
struct FActionAbilityBranchInfo
{
	GENERATED_BODY()

	UPROPERTY( EditDefaultsOnly )
	FGameplayTag InputTag;

	UPROPERTY( EditDefaultsOnly )
	FGameplayTagRequirements ConditionTagRequirements;

	UPROPERTY( EditDefaultsOnly )
	TSubclassOf<UGameplayAbility_Action> NextActionAbility;

	bool IsBranchable( const FGameplayTag& BranchInputTag, const FGameplayTagContainer& OwnedTagList ) const;
};

UCLASS()
class PROJECTHP_API UActionAbilitySetDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	TSubclassOf<UGameplayAbility_Action> FindBranchActionAbility( const FGameplayTag& InputTag, const FGameplayTagContainer& OwnedTagList ) const;
	const TArray<FActionAbilityBranchInfo>& GetBranchInfoList() const { return BranchInfoList; }

private:
	UPROPERTY( EditDefaultsOnly )
	TArray<FActionAbilityBranchInfo> BranchInfoList;
};

UCLASS()
class PROJECTHP_API UGameplayAbility_Action : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGameplayAbility_Action();

	virtual void ActivateAbility( const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData ) override;
	TSubclassOf<UGameplayAbility_Action> FindBranchActionAbility( const FGameplayTag& InputTag, const FGameplayTagContainer& OwnedTagList ) const;
	const TArray<FActionAbilityBranchInfo>& GetBranchInfoList() const { return BranchInfoList; }
	const TArray<TObjectPtr<const UActionAbilitySetDataAsset>>& GetBranchSetList() const { return BranchSetList; }

private:
	UFUNCTION()
	void HandleMontageEnded();

	bool BranchActionAbility( const UGameplayAbility_Action* ActionAbility );

private:
	UPROPERTY( EditDefaultsOnly, Category = "Action" )
	TObjectPtr<UAnimMontage> AnimMontage;

	UPROPERTY( EditDefaultsOnly, Category = "Action" )
	TArray<FActionAbilityBranchInfo> BranchInfoList;

	UPROPERTY( EditDefaultsOnly, Category = "Action" )
	TArray<TObjectPtr<const UActionAbilitySetDataAsset>> BranchSetList;
};
