#include "GameplayAbility_Action.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Character/PlayerCharacter.h"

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

void UGameplayAbility_Action::HandleMontageEnded()
{
	EndAbility( CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false );
}