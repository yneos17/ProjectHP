#include "ActionBranchList.h"

#include "ActorComponent/PlayerAbilitySystemComponent.h"
#include "ActorComponent/PlayerInputActorComponent.h"
#include "Character/GameplayAbility_Action.h"
#include "Character/PlayerCharacter.h"

TSubclassOf<UGameplayAbility_Action> FActionBranchList::FindBranchActionAbility( const APlayerCharacter* PlayerCharacter ) const
{
	if( PlayerCharacter == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "PlayerCharacter가 nullptr입니다." );
		return nullptr;
	}

	const UPlayerInputActorComponent* PlayerInputActorComponent = PlayerCharacter->GetPlayerInputActorComponent();
	const FGameplayTagContainer& OwnedTagList = PlayerCharacter->GetPlayerAbilitySystemComponent()->GetOwnedGameplayTags();

	for( const FActionAbilityBranchInfo& BranchInfo : BranchInfoList )
	{
		if( PlayerInputActorComponent->CheckHasInputTag( BranchInfo.InputTag ) && BranchInfo.ConditionTagRequirements.RequirementsMet( OwnedTagList ) )
			return BranchInfo.NextActionAbility;
	}

	for( const UActionAbilityBranchSetInfo* BranchSetInfo : BranchSetInfoList )
	{
		if( BranchSetInfo == nullptr )
			continue;

		for( const FActionAbilityBranchInfo& BranchInfo : BranchSetInfo->BranchInfoList )
		{
			if( PlayerInputActorComponent->CheckHasInputTag( BranchInfo.InputTag ) && BranchInfo.ConditionTagRequirements.RequirementsMet( OwnedTagList ) )
				return BranchInfo.NextActionAbility;
		}
	}

	return nullptr;
}
