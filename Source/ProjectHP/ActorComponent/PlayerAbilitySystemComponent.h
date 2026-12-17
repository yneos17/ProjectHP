#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayTagContainer.h"
#include "PlayerAbilitySystemComponent.generated.h"

struct FActionAbilityBranchInfo;
struct FActionBranchList;
class UGameplayAbility_Action;
class UActionAbilityBranchSetInfo;
class APlayerCharacter;

UCLASS()
class PROJECTHP_API UPlayerAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	virtual void TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction ) override;
	virtual bool GetShouldTick() const override;
	virtual void NotifyAbilityActivated( const FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability ) override;

	bool RegisterDefaultBranchSetInfo( const UActionAbilityBranchSetInfo* BranchSetInfo );

private:
	void TryBranchActionAbility();
	TSubclassOf<UGameplayAbility_Action> FindNextActionAbility() const;

	void GiveBranchListActionAbility( const FActionBranchList& BranchList, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles );
	void GiveActionAbility( const TSubclassOf<UGameplayAbility_Action>& ActionAbility, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles );

	UPROPERTY()
	TObjectPtr<const UActionAbilityBranchSetInfo> DefaultBranchSetInfo;

	TWeakObjectPtr<UGameplayAbility_Action> CurrentActionAbility;
};
