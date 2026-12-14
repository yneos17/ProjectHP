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
	void PressedAbilityInputTag( const FGameplayTag& InputTag );
	void ProcessAbilityInput( bool bGamePaused );
	void SetCurrentActionAbility( UGameplayAbility_Action* ActionAbility );

	TArray<FGameplayAbilitySpecHandle> RegisterAbilitySet( const UActionAbilitySetDataAsset* AbilitySet );
	void RemoveAbilityList( const TArray<FGameplayAbilitySpecHandle>& AbilitySpecHandles );

private:
	void RegisterAbilitySet_GiveBranchInfoList( const TArray<FActionAbilityBranchInfo>& BranchInfoList, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles );
	void RegisterAbilitySet_GiveActionAbility( const TSubclassOf<UGameplayAbility_Action>& ActionAbility, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles );
	bool TryBranchActionAbility( const FGameplayTag& InputTag );

	UPROPERTY()
	TObjectPtr<const UActionAbilitySetDataAsset> RootActionAbilitySet;

	TArray<FGameplayTag> PressedInputTagList;
	TWeakObjectPtr<UGameplayAbility_Action> CurrentActionAbility;
};
