#include "ActionBranchList.h"

#include "Actor/Condition.h"
#include "ActorComponent/PlayerInputActorComponent.h"
#include "Character/GameplayAbility_Action.h"
#include "Character/PlayerCharacter.h"

bool FActionAbilityBranchInfo::CheckBranchable( const APlayerCharacter* PlayerCharacter ) const
{
	//MJTODO InputTag를 Condition과 통합할 지 고민. 통합하면 Condition이 비어있는 경우 에러메시지 필요.
	if( PlayerCharacter->GetPlayerInputActorComponent()->CheckHasInputTag( InputTag ) == false )
		return false;

	return Condition ? Condition->CheckCondition( PlayerCharacter ) == EConditionResult::True : true;
}

TSubclassOf<UGameplayAbility_Action> FActionBranchList::FindBranchActionAbility( const APlayerCharacter* PlayerCharacter ) const
{
	if( PlayerCharacter == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "PlayerCharacter가 nullptr입니다." );
		return nullptr;
	}

	for( const FActionAbilityBranchInfo& BranchInfo : BranchInfoList )
	{
		if( BranchInfo.CheckBranchable( PlayerCharacter ) )
			return BranchInfo.NextActionAbility;
	}

	for( const UActionAbilityBranchSetInfo* BranchSetInfo : BranchSetInfoList )
	{
		if( BranchSetInfo == nullptr )
			continue;

		for( const FActionAbilityBranchInfo& BranchInfo : BranchSetInfo->BranchInfoList )
		{
			if( BranchInfo.CheckBranchable( PlayerCharacter ) )
				return BranchInfo.NextActionAbility;
		}
	}

	return nullptr;
}
