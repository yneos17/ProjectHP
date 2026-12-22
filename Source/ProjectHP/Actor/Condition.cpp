#include "Condition.h"

#include "ActorComponent/EquipmentActorComponent.h"
#include "ActorComponent/PlayerAbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"

EConditionResult UCondition_And::CheckCondition( const AActor* OwnerActor ) const
{
	for( const UCondition* Condition : ConditionList )
	{
		if( Condition == nullptr )
		{
			MJ_ASSERT_DEV( "김민진", false, "And Condition에 비어 있는 항목이 있습니다. [%#]", GetPathName() );
			return EConditionResult::Error;
		}

		const EConditionResult Result = Condition->CheckCondition( OwnerActor );
		if( Result != EConditionResult::True )
			return Result;
	}

	return EConditionResult::True;
}

EConditionResult UCondition_Or::CheckCondition( const AActor* OwnerActor ) const
{
	for( const UCondition* Condition : ConditionList )
	{
		if( Condition == nullptr )
		{
			MJ_ASSERT_DEV( "김민진", false, "Or Condition에 비어 있는 항목이 있습니다. [%#]", GetPathName() );
			return EConditionResult::Error;
		}

		const EConditionResult Result = Condition->CheckCondition( OwnerActor );
		if( Result != EConditionResult::False )
			return Result;
	}

	return EConditionResult::False;
}

EConditionResult UCondition_Not::CheckCondition( const AActor* OwnerActor ) const
{
	if( Condition == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "Not Condition이 비어 있습니다. [%#]", GetPathName() );
		return EConditionResult::Error;
	}

	const EConditionResult Result = Condition->CheckCondition( OwnerActor );
	if( Result == EConditionResult::Error )
		return EConditionResult::Error;

	return Result == EConditionResult::True ? EConditionResult::False : EConditionResult::True;
}

EConditionResult UCondition_Tag::CheckCondition( const AActor* OwnerActor ) const
{
	const APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>( OwnerActor );
	if( PlayerCharacter == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "Tag Condition의 OwnerActor가 PlayerCharacter가 아닙니다. [%#]", GetPathName() );
		return EConditionResult::Error;
	}

	if( Tag.IsValid() == false )
	{
		MJ_ASSERT_DEV( "김민진", false, "Tag Condition의 Tag가 비어 있습니다. [%#]", GetPathName() );
		return EConditionResult::Error;
	}

	return PlayerCharacter->GetPlayerAbilitySystemComponent()->HasMatchingGameplayTag( Tag ) ? EConditionResult::True : EConditionResult::False;
}

EConditionResult UCondition_EquipType::CheckCondition( const AActor* OwnerActor ) const
{
	const APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>( OwnerActor );
	if( PlayerCharacter == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "EquipType Condition의 OwnerActor가 PlayerCharacter가 아닙니다. [%#]", GetPathName() );
		return EConditionResult::Error;
	}

	if( EquipmentTypeTag.IsValid() == false )
	{
		MJ_ASSERT_DEV( "김민진", false, "EquipType Condition의 EquipmentTypeTag가 비어 있습니다. [%#]", GetPathName() );
		return EConditionResult::Error;
	}

	return PlayerCharacter->GetEquipmentActorComponent()->CheckEquippedType( EquipmentTypeTag ) ? EConditionResult::True : EConditionResult::False;
}
