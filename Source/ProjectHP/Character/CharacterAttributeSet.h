#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "CharacterAttributeSet.generated.h"

UCLASS()
class PROJECTHP_API UCharacterAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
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
