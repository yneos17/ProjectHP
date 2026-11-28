#include "PlayerAbilitySystemComponent.h"

#include "Character/ActionAbilitySetDataAsset.h"
#include "Character/GameplayAbility_Action.h"

void UPlayerAbilitySystemComponent::PressedAbilityInputTag( const FGameplayTag& InputTag )
{
	if( InputTag.IsValid() )
		PressedInputTagList.AddUnique( InputTag );
}

void UPlayerAbilitySystemComponent::ProcessAbilityInput( bool bGamePaused )
{
	if( bGamePaused == false )
	{
		for( const FGameplayTag& InputTag : PressedInputTagList )
		{
			if( TryActivateByInputTag( InputTag ) || TryBranchFromCurrentAction( InputTag ) )
				break;
		}
	}

	PressedInputTagList.Reset();
}

void UPlayerAbilitySystemComponent::SetCurrentActionAbility( UGameplayAbility_Action* ActionAbility )
{
	CurrentActionAbility = ActionAbility;
}

TArray<FGameplayAbilitySpecHandle> UPlayerAbilitySystemComponent::RegisterAbilitySet( const UActionAbilitySetDataAsset* AbilitySet )
{
	TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;

	if( IsOwnerActorAuthoritative() == false || AbilitySet == nullptr )
		return AbilitySpecHandles;

	for( const FActionAbilityInfo& ActionAbilityInfo : AbilitySet->ActionAbilityInfoList )
	{
		FGameplayAbilitySpec AbilitySpec( ActionAbilityInfo.ActionAbility, 1 );

		if( ActionAbilityInfo.InputTag.IsValid() )
			AbilitySpec.DynamicAbilityTags.AddTag( ActionAbilityInfo.InputTag );

		FGameplayTagRequirements;
		AbilitySpec.DynamicAbilityTags;

		AbilitySpecHandles.Add( GiveAbility( AbilitySpec ) );
	}

	return AbilitySpecHandles;
}

void UPlayerAbilitySystemComponent::RemoveAbilitiyList( const TArray<FGameplayAbilitySpecHandle>& AbilitySpecHandles )
{
	if( IsOwnerActorAuthoritative() == false )
		return;

	for( const FGameplayAbilitySpecHandle& AbilitySpecHandle : AbilitySpecHandles )
		ClearAbility( AbilitySpecHandle );
}

bool UPlayerAbilitySystemComponent::TryBranchFromCurrentAction( const FGameplayTag& InputTag )
{
	if( CurrentActionAbility.IsValid() == false || CurrentActionAbility->IsActive() == false )
		return false;

	FGameplayTagContainer OwnedTagList;
	GetOwnedGameplayTags( OwnedTagList );

	const FGameplayTag NextAbilityTag = CurrentActionAbility->FindBranchAbilityTag( InputTag, OwnedTagList );
	if( NextAbilityTag.IsValid() == false )
		return false;

	TryActivateAbilitiyListByTag( FGameplayTagContainer( NextAbilityTag ) );
	return true;
}

bool UPlayerAbilitySystemComponent::TryActivateByInputTag( const FGameplayTag& InputTag )
{
	for( const FGameplayAbilitySpec& AbilitySpec : ActivatableAbilities.Items )
	{
		if( AbilitySpec.Ability == nullptr || AbilitySpec.IsActive() || AbilitySpec.DynamicAbilityTags.HasTagExact( InputTag ) == false )
			continue;

		if( TryActivateAbility( AbilitySpec.Handle ) )
			return true;
	}

	return false;
}