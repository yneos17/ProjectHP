#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayTagContainer.h"
#include "Character/ActionBranchList.h"
#include "GameplayAbility_Action.generated.h"

class UAnimMontage;

UCLASS()
class PROJECTHP_API UGameplayAbility_Action : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGameplayAbility_Action();

	virtual void ActivateAbility( const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData ) override;

	const FActionBranchList& GetBranchList() const { return BranchList; }

private:
	UFUNCTION()
	void HandleMontageEnded();

	bool BranchActionAbility( const UGameplayAbility_Action* ActionAbility );

private:
	UPROPERTY( EditDefaultsOnly, Category = "Action" )
	TObjectPtr<UAnimMontage> AnimMontage;

	UPROPERTY( EditDefaultsOnly, Category = "Action" )
	FActionBranchList BranchList;
};
