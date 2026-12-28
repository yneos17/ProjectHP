#include "Character/CharacterAttributeSet.h"

#include "GameFramework/Actor.h"
#include "GameplayEffectExtension.h"

UDamageGameplayEffect::UDamageGameplayEffect()
{
	FSetByCallerFloat SetByCallerMagnitude;
	SetByCallerMagnitude.DataName = GetDamageSetByCallerName();

	FGameplayModifierInfo ModifierInfo;
	ModifierInfo.Attribute = UCharacterAttributeSet::GetHealthPointAttribute();
	ModifierInfo.ModifierOp = EGameplayModOp::Additive;
	ModifierInfo.ModifierMagnitude = FGameplayEffectModifierMagnitude( SetByCallerMagnitude );

	Modifiers.Add( ModifierInfo );
}

FName UDamageGameplayEffect::GetDamageSetByCallerName()
{
	return FName( UCharacterAttributeSet::GetHealthPointAttribute().GetName() );
}

void UCharacterAttributeSet::PostGameplayEffectExecute( const FGameplayEffectModCallbackData& Data )
{
	Super::PostGameplayEffectExecute( Data );

	if( Data.EvaluatedData.Attribute != GetHealthPointAttribute() )
		return;

	SetHealthPoint( FMath::Clamp( GetHealthPoint(), 0.0f, GetMaxHealthPoint() ) );

	// MJTODO 로그 지우기
	MJ_LOG_DEV( "김민진", "[%#] 데미지 [%#], 남은 체력 [%#] / [%#]", GetOwningActor()->GetName(), -Data.EvaluatedData.Magnitude, GetHealthPoint(), GetMaxHealthPoint() );

	//MJTODO 죽음 처리 필요
}
