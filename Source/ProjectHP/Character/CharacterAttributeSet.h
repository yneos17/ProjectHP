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
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER( UCharacterAttributeSet, AttackPoint )
	GAMEPLAYATTRIBUTE_VALUE_GETTER( AttackPoint )
	GAMEPLAYATTRIBUTE_VALUE_SETTER( AttackPoint )
	GAMEPLAYATTRIBUTE_VALUE_INITTER( AttackPoint )

private:
	UPROPERTY()
	FGameplayAttributeData AttackPoint;
};
