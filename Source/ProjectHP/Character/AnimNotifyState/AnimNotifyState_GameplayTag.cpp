#include "Character/AnimNotifyState/AnimNotifyState_GameplayTag.h"

#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/SkeletalMeshComponent.h"
#include "Character/PlayerCharacter.h"
#include "ActorComponent/PlayerAbilitySystemComponent.h"

UAnimNotifyState_GameplayTag::UAnimNotifyState_GameplayTag()
{
	__noop;
}

void UAnimNotifyState_GameplayTag::NotifyBegin( USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference )
{
	Super::NotifyBegin( MeshComp, Animation, TotalDuration, EventReference );

	if( MeshComp == nullptr )
		return;

	APlayerCharacter* OwnerPlayerCharacter = Cast<APlayerCharacter>( MeshComp->GetOwner() );
	if( OwnerPlayerCharacter == nullptr )
		return;

	UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = OwnerPlayerCharacter->GetPlayerAbilitySystemComponent();
	if( PlayerAbilitySystemComponent == nullptr || Tag.IsValid() == false )
		return;

	PlayerAbilitySystemComponent->AddLooseGameplayTag( Tag );
}

void UAnimNotifyState_GameplayTag::NotifyEnd( USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference )
{
	Super::NotifyEnd( MeshComp, Animation, EventReference );

	if( MeshComp == nullptr )
		return;

	APlayerCharacter* OwnerPlayerCharacter = Cast<APlayerCharacter>( MeshComp->GetOwner() );
	if( OwnerPlayerCharacter == nullptr )
		return;

	UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = OwnerPlayerCharacter->GetPlayerAbilitySystemComponent();
	if( PlayerAbilitySystemComponent == nullptr || Tag.IsValid() == false )
		return;

	PlayerAbilitySystemComponent->RemoveLooseGameplayTag( Tag );
}