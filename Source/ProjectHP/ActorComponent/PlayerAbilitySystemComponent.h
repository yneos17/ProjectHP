#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayTagContainer.h"
#include "PlayerAbilitySystemComponent.generated.h"

class UGameplayAbility_Action;
class UActionAbilitySetDataAsset;

UCLASS()
class PROJECTHP_API UPlayerAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	void PressedAbilityInputTag( const FGameplayTag& InputTag );
	void ProcessAbilityInput( bool bGamePaused );
	void SetCurrentActionAbility( UGameplayAbility_Action* ActionAbility );

	TArray<FGameplayAbilitySpecHandle> RegisterAbilitySet( const UActionAbilitySetDataAsset* AbilitySet );
	void RemoveAbilitiyList( const TArray<FGameplayAbilitySpecHandle>& AbilitySpecHandles );

private:
	bool TryBranchFromCurrentAction( const FGameplayTag& InputTag );
	bool TryActivateByInputTag( const FGameplayTag& InputTag );

	TArray<FGameplayTag> PressedInputTagList;
	TWeakObjectPtr<UGameplayAbility_Action> CurrentActionAbility;
};