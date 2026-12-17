#include "PlayerAbilitySystemComponent.h"

#include "Character/GameplayAbility_Action.h"
#include "Character/PlayerCharacter.h"
#include "ActorComponent/PlayerInputActorComponent.h"

void UPlayerAbilitySystemComponent::TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction )
{
	Super::TickComponent( DeltaTime, TickType, ThisTickFunction );

	TryBranchActionAbility();
}

bool UPlayerAbilitySystemComponent::GetShouldTick() const
{
	return true;
}

void UPlayerAbilitySystemComponent::TryBranchActionAbility()
{
	const TSubclassOf<UGameplayAbility_Action> NextActionAbility = FindNextActionAbility();
	if( NextActionAbility == nullptr )
		return;

	const FGameplayAbilitySpec* NextAbilitySpec = FindAbilitySpecFromClass( NextActionAbility );
	if( NextAbilitySpec == nullptr )
		return;

	TryActivateAbility( NextAbilitySpec->Handle );
}

TSubclassOf<UGameplayAbility_Action> UPlayerAbilitySystemComponent::FindNextActionAbility() const
{
	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>( GetOwner() );
	if( PlayerCharacter == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "PlayerCharacter가 없습니다." );
		return nullptr;
	}

	if( DefaultBranchSetInfo == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "DefaultBranchSetInfo가 없습니다." );
		return nullptr;
	}

	if( CurrentActionAbility.IsValid() && CurrentActionAbility->IsActive() )
	{
		return CurrentActionAbility->GetBranchList().FindBranchActionAbility( PlayerCharacter );
	}
	else
	{
		for( const FActionAbilityBranchInfo& BranchInfo : DefaultBranchSetInfo->BranchInfoList )
		{
			if( PlayerCharacter->GetPlayerInputActorComponent()->CheckHasInputTag( BranchInfo.InputTag ) && BranchInfo.ConditionTagRequirements.RequirementsMet( GetOwnedGameplayTags() ) )
				return BranchInfo.NextActionAbility;
		}
	}

	return nullptr;
}

void UPlayerAbilitySystemComponent::NotifyAbilityActivated( const FGameplayAbilitySpecHandle Handle, UGameplayAbility* Ability )
{
	Super::NotifyAbilityActivated( Handle, Ability );

	if( UGameplayAbility_Action* ActionAbility = Cast<UGameplayAbility_Action>( Ability ) )
		CurrentActionAbility = ActionAbility;
}

bool UPlayerAbilitySystemComponent::RegisterDefaultBranchSetInfo( const UActionAbilityBranchSetInfo* BranchSetInfo )
{
	if( BranchSetInfo == nullptr )
		return false;

	DefaultBranchSetInfo = BranchSetInfo;

	if( IsOwnerActorAuthoritative() == false )
		return false;

	TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;
	for( const FActionAbilityBranchInfo& BranchInfo : DefaultBranchSetInfo->BranchInfoList )
		GiveActionAbility( BranchInfo.NextActionAbility, AbilitySpecHandles );

	return true;
}

void UPlayerAbilitySystemComponent::GiveBranchListActionAbility( const FActionBranchList& BranchList, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles )
{
	for( const FActionAbilityBranchInfo& BranchInfo : BranchList.BranchInfoList )
		GiveActionAbility( BranchInfo.NextActionAbility, OutAbilitySpecHandles );

	for( const UActionAbilityBranchSetInfo* BranchSetInfo : BranchList.BranchSetInfoList )
	{
		if( BranchSetInfo == nullptr )
			continue;

		for( const FActionAbilityBranchInfo& BranchInfo : BranchSetInfo->BranchInfoList )
			GiveActionAbility( BranchInfo.NextActionAbility, OutAbilitySpecHandles );
	}
}

void UPlayerAbilitySystemComponent::GiveActionAbility( const TSubclassOf<UGameplayAbility_Action>& ActionAbility, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles )
{
	if( ActionAbility == nullptr || FindAbilitySpecFromClass( ActionAbility ) != nullptr )
		return;

	OutAbilitySpecHandles.Add( GiveAbility( FGameplayAbilitySpec( ActionAbility, 1 ) ) );

	const UGameplayAbility_Action* ActionAbilityDefault = ActionAbility->GetDefaultObject<UGameplayAbility_Action>();
	GiveBranchListActionAbility( ActionAbilityDefault->GetBranchList(), OutAbilitySpecHandles );
}