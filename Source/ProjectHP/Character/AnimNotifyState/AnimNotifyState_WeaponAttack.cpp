#include "Character/AnimNotifyState/AnimNotifyState_WeaponAttack.h"

#include "ActorComponent/AttackActorComponent.h"
#include "Character/GameCharacter.h"
#include "Components/SkeletalMeshComponent.h"

void UAnimNotifyState_WeaponAttack::NotifyBegin( USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference )
{
	Super::NotifyBegin( MeshComp, Animation, TotalDuration, EventReference );

	if( MeshComp == nullptr )
		return;

	AGameCharacter* OwnerCharacter = Cast<AGameCharacter>( MeshComp->GetOwner() );
	if( OwnerCharacter == nullptr )
		return;

	OwnerCharacter->GetAttackActorComponent()->AddWeaponAttack( this, EquipSlotTag, DamageRate );
}

void UAnimNotifyState_WeaponAttack::NotifyEnd( USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference )
{
	Super::NotifyEnd( MeshComp, Animation, EventReference );

	if( MeshComp == nullptr )
		return;

	AGameCharacter* OwnerCharacter = Cast<AGameCharacter>( MeshComp->GetOwner() );
	if( OwnerCharacter == nullptr )
		return;

	OwnerCharacter->GetAttackActorComponent()->ReserveRemoveWeaponAttack( this );
}
