#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CharacterStatDataAsset.generated.h"

UCLASS()
class PROJECTHP_API UCharacterStatDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY( EditDefaultsOnly )
	float MaxHealthPoint = 0.0f;

	UPROPERTY( EditDefaultsOnly )
	float AttackPoint = 0.0f;
};
