#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GameplayAbility_Action.generated.h"

class UAnimMontage;

USTRUCT( BlueprintType )
struct FActionAbilityBranchInfo
{
	GENERATED_BODY()

	UPROPERTY( EditDefaultsOnly )
	FGameplayTag InputTag;

	UPROPERTY( EditDefaultsOnly )
	FGameplayTag NextAbilityTag;
};

UCLASS()
class PROJECTHP_API UGameplayAbility_Action : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGameplayAbility_Action();

	virtual void ActivateAbility( const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData ) override;
	FGameplayTag FindBranchAbilityTag( const FGameplayTag& InputTag, const FGameplayTagContainer& OwnedTagList ) const;

private:
	UFUNCTION()
	void HandleMontageEnded();

	bool BranchActionAbility( const UGameplayAbility_Action* ActionAbility );

private:
	UPROPERTY( EditDefaultsOnly, Category = "Action" )
	TObjectPtr<UAnimMontage> AnimMontage;

	UPROPERTY( EditDefaultsOnly, Category = "Action" )
	TArray<FActionAbilityBranchInfo> BranchInfoList;
};
