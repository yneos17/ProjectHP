#include "GameplayAbility_Action.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "ActorComponent/PlayerAbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"

bool FActionAbilityBranchInfo::IsBranchable( const FGameplayTag& BranchInputTag, const FGameplayTagContainer& OwnedTagList ) const
{
	return InputTag == BranchInputTag && ConditionTagRequirements.RequirementsMet( OwnedTagList );
}

TSubclassOf<UGameplayAbility_Action> UActionAbilitySetDataAsset::FindBranchActionAbility( const FGameplayTag& InputTag, const FGameplayTagContainer& OwnedTagList ) const
{
	for( const FActionAbilityBranchInfo& BranchInfo : BranchInfoList )
	{
		if( BranchInfo.IsBranchable( InputTag, OwnedTagList ) )
			return BranchInfo.NextActionAbility;
	}

	return nullptr;
}

UGameplayAbility_Action::UGameplayAbility_Action()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	ActivationOwnedTags.AddTag( TAG_State_MoveBlock );
}

void UGameplayAbility_Action::ActivateAbility( const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData )
{
	if( AnimMontage == nullptr || CommitAbility( Handle, ActorInfo, ActivationInfo ) == false )
	{
		EndAbility( Handle, ActorInfo, ActivationInfo, true, true );
		return;
	}

	if( UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = Cast<UPlayerAbilitySystemComponent>( GetAbilitySystemComponentFromActorInfo() ) )
		PlayerAbilitySystemComponent->SetCurrentActionAbility( this );

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>( GetAvatarActorFromActorInfo() );
	if( PlayerCharacter != nullptr )
		PlayerCharacter->PostBranchAction();

	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy( this, NAME_None, AnimMontage );
	MontageTask->OnCompleted.AddDynamic( this, &UGameplayAbility_Action::HandleMontageEnded );
	MontageTask->OnBlendOut.AddDynamic( this, &UGameplayAbility_Action::HandleMontageEnded );
	MontageTask->OnInterrupted.AddDynamic( this, &UGameplayAbility_Action::HandleMontageEnded );
	MontageTask->OnCancelled.AddDynamic( this, &UGameplayAbility_Action::HandleMontageEnded );
	MontageTask->ReadyForActivation();
}

TSubclassOf<UGameplayAbility_Action> UGameplayAbility_Action::FindBranchActionAbility( const FGameplayTag& InputTag, const FGameplayTagContainer& OwnedTagList ) const
{
	for( const FActionAbilityBranchInfo& BranchInfo : BranchInfoList )
	{
		if( BranchInfo.IsBranchable( InputTag, OwnedTagList ) )
			return BranchInfo.NextActionAbility;
	}

	for( const UActionAbilitySetDataAsset* BranchSet : BranchSetList )
	{
		if( BranchSet == nullptr )
			continue;

		const TSubclassOf<UGameplayAbility_Action> NextActionAbility = BranchSet->FindBranchActionAbility( InputTag, OwnedTagList );
		if( NextActionAbility != nullptr )
			return NextActionAbility;
	}

	return nullptr;
}

void UGameplayAbility_Action::HandleMontageEnded()
{
	EndAbility( CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false );
}