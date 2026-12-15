#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayTagContainer.h"
#include "PlayerAbilitySystemComponent.generated.h"

class UGameplayAbility_Action;
class UActionAbilitySetDataAsset;
struct FActionAbilityBranchInfo;

UCLASS()
class PROJECTHP_API UPlayerAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	bool TryBranchActionAbility( const FGameplayTag& InputTag );
	void SetCurrentActionAbility( UGameplayAbility_Action* ActionAbility );

	TArray<FGameplayAbilitySpecHandle> RegisterAbilitySet( const UActionAbilitySetDataAsset* AbilitySet );
	void RemoveAbilityList( const TArray<FGameplayAbilitySpecHandle>& AbilitySpecHandles );

private:
	void RegisterAbilitySet_GiveBranchInfoList( const TArray<FActionAbilityBranchInfo>& BranchInfoList, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles );
	void RegisterAbilitySet_GiveActionAbility( const TSubclassOf<UGameplayAbility_Action>& ActionAbility, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles );

	UPROPERTY()
	TObjectPtr<const UActionAbilitySetDataAsset> RootActionAbilitySet;

	TWeakObjectPtr<UGameplayAbility_Action> CurrentActionAbility;
};
