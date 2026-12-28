#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "GameplayEffect.h"
#include "CharacterAttributeSet.generated.h"

struct FGameplayEffectModCallbackData;

UCLASS()
class PROJECTHP_API UDamageGameplayEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UDamageGameplayEffect();

	static FName GetDamageSetByCallerName();
};

UCLASS()
class PROJECTHP_API UCharacterAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	virtual void PostGameplayEffectExecute( const FGameplayEffectModCallbackData& Data ) override;

	GAMEPLAYATTRIBUTE_PROPERTY_GETTER( UCharacterAttributeSet, HealthPoint )
	GAMEPLAYATTRIBUTE_VALUE_GETTER( HealthPoint )
	GAMEPLAYATTRIBUTE_VALUE_SETTER( HealthPoint )
	GAMEPLAYATTRIBUTE_VALUE_INITTER( HealthPoint )

	GAMEPLAYATTRIBUTE_PROPERTY_GETTER( UCharacterAttributeSet, MaxHealthPoint )
	GAMEPLAYATTRIBUTE_VALUE_GETTER( MaxHealthPoint )
	GAMEPLAYATTRIBUTE_VALUE_SETTER( MaxHealthPoint )
	GAMEPLAYATTRIBUTE_VALUE_INITTER( MaxHealthPoint )

	GAMEPLAYATTRIBUTE_PROPERTY_GETTER( UCharacterAttributeSet, AttackPoint )
	GAMEPLAYATTRIBUTE_VALUE_GETTER( AttackPoint )
	GAMEPLAYATTRIBUTE_VALUE_SETTER( AttackPoint )
	GAMEPLAYATTRIBUTE_VALUE_INITTER( AttackPoint )

private:
	UPROPERTY()
	FGameplayAttributeData HealthPoint;

	UPROPERTY()
	FGameplayAttributeData MaxHealthPoint;

	UPROPERTY()
	FGameplayAttributeData AttackPoint;
};
