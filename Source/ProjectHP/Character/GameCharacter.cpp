#include "Character/GameCharacter.h"

#include "ActorComponent/EquipmentActorComponent.h"
#include "Character/CharacterAttributeSet.h"
#include "Character/CharacterStatDataAsset.h"
#include "Components/CapsuleComponent.h"

AGameCharacter::AGameCharacter()
{
	CharacterAttributeSet = CreateDefaultSubobject<UCharacterAttributeSet>( TEXT( "CharacterAttributeSet" ) );
	EquipmentActorComponent = CreateDefaultSubobject<UEquipmentActorComponent>( TEXT( "EquipmentActorComponent" ) );
}

void AGameCharacter::BeginPlay()
{
	InitCharacterStat();

	Super::BeginPlay();
}

void AGameCharacter::InitCharacterStat()
{
	if( CharacterStat == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "[%#]의 CharacterStat이 없습니다.", GetName() );
		return;
	}

	CharacterAttributeSet->InitMaxHealthPoint( CharacterStat->MaxHealthPoint );
	CharacterAttributeSet->InitHealthPoint( CharacterStat->MaxHealthPoint );
	CharacterAttributeSet->InitAttackPoint( CharacterStat->AttackPoint );
}

FVector AGameCharacter::GetActorTopLocation() const
{
	FVector ActorBottomLocation = GetActorLocation();

	const float HalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	ActorBottomLocation.Z += HalfHeight;

	return ActorBottomLocation;
}

FVector AGameCharacter::GetActorBottomLocation() const
{
	FVector ActorBottomLocation = GetActorLocation();

	const float HalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	ActorBottomLocation.Z -= HalfHeight;

	return ActorBottomLocation;
}