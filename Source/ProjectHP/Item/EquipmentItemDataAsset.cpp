#include "Item/EquipmentItemDataAsset.h"

#include "ActorComponent/EquipmentActorComponent.h"
#include "Character/CharacterAttributeSet.h"
#include "Character/PlayerCharacter.h"

UEquipmentStatGameplayEffect::UEquipmentStatGameplayEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;

	AddStatModifier( UCharacterAttributeSet::GetAttackPointAttribute() );
}

FName UEquipmentStatGameplayEffect::GetSetByCallerName( const FGameplayAttribute& Attribute )
{
	return FName( Attribute.GetName() );
}

void UEquipmentStatGameplayEffect::AddStatModifier( const FGameplayAttribute& Attribute )
{
	FSetByCallerFloat SetByCallerMagnitude;
	SetByCallerMagnitude.DataName = GetSetByCallerName( Attribute );

	FGameplayModifierInfo ModifierInfo;
	ModifierInfo.Attribute = Attribute;
	ModifierInfo.ModifierOp = EGameplayModOp::Additive;
	ModifierInfo.ModifierMagnitude = FGameplayEffectModifierMagnitude( SetByCallerMagnitude );

	Modifiers.Add( ModifierInfo );
}

bool UEquipmentItemDataAsset::UseItem( APlayerCharacter* PlayerCharacter ) const
{
	return PlayerCharacter->GetEquipmentActorComponent()->Equip( this );
}
