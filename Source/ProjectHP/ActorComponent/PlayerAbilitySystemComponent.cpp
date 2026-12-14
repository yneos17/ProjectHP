#include "PlayerAbilitySystemComponent.h"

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
			if( TryBranchActionAbility( InputTag ) )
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

	if( AbilitySet == nullptr )
		return AbilitySpecHandles;

	RootActionAbilitySet = AbilitySet;

	if( IsOwnerActorAuthoritative() == false )
		return AbilitySpecHandles;

	RegisterAbilitySet_GiveBranchInfoList( AbilitySet->GetBranchInfoList(), AbilitySpecHandles );

	return AbilitySpecHandles;
}

void UPlayerAbilitySystemComponent::RegisterAbilitySet_GiveBranchInfoList( const TArray<FActionAbilityBranchInfo>& BranchInfoList, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles )
{
	for( const FActionAbilityBranchInfo& BranchInfo : BranchInfoList )
		RegisterAbilitySet_GiveActionAbility( BranchInfo.NextActionAbility, OutAbilitySpecHandles );
}

void UPlayerAbilitySystemComponent::RegisterAbilitySet_GiveActionAbility( const TSubclassOf<UGameplayAbility_Action>& ActionAbility, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles )
{
	if( ActionAbility == nullptr || FindAbilitySpecFromClass( ActionAbility ) != nullptr )
		return;

	OutAbilitySpecHandles.Add( GiveAbility( FGameplayAbilitySpec( ActionAbility, 1 ) ) );

	const UGameplayAbility_Action* ActionAbilityDefault = ActionAbility->GetDefaultObject<UGameplayAbility_Action>();
	RegisterAbilitySet_GiveBranchInfoList( ActionAbilityDefault->GetBranchInfoList(), OutAbilitySpecHandles );

	for( const UActionAbilitySetDataAsset* BranchSet : ActionAbilityDefault->GetBranchSetList() )
	{
		if( BranchSet != nullptr )
			RegisterAbilitySet_GiveBranchInfoList( BranchSet->GetBranchInfoList(), OutAbilitySpecHandles );
	}
}

void UPlayerAbilitySystemComponent::RemoveAbilityList( const TArray<FGameplayAbilitySpecHandle>& AbilitySpecHandles )
{
	if( IsOwnerActorAuthoritative() == false )
		return;

	for( const FGameplayAbilitySpecHandle& AbilitySpecHandle : AbilitySpecHandles )
		ClearAbility( AbilitySpecHandle );
}

bool UPlayerAbilitySystemComponent::TryBranchActionAbility( const FGameplayTag& InputTag )
{
	FGameplayTagContainer OwnedTagList;
	GetOwnedGameplayTags( OwnedTagList );

	TSubclassOf<UGameplayAbility_Action> NextActionAbility;
	if( CurrentActionAbility.IsValid() && CurrentActionAbility->IsActive() )
		NextActionAbility = CurrentActionAbility->FindBranchActionAbility( InputTag, OwnedTagList );
	else if( RootActionAbilitySet != nullptr )
		NextActionAbility = RootActionAbilitySet->FindBranchActionAbility( InputTag, OwnedTagList );

	if( NextActionAbility == nullptr )
		return false;

	const FGameplayAbilitySpec* NextAbilitySpec = FindAbilitySpecFromClass( NextActionAbility );
	if( NextAbilitySpec == nullptr )
		return false;

	return TryActivateAbility( NextAbilitySpec->Handle );
}
