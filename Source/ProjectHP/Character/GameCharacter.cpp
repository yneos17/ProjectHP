#include "Character/GameCharacter.h"

#include "ActorComponent/EquipmentActorComponent.h"
#include "Components/CapsuleComponent.h"

AGameCharacter::AGameCharacter()
{
	EquipmentActorComponent = CreateDefaultSubobject<UEquipmentActorComponent>( TEXT( "EquipmentActorComponent" ) );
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