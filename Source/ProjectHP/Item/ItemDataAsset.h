#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemDataAsset.generated.h"

class APlayerCharacter;

UCLASS( Abstract, BlueprintType )
class PROJECTHP_API UItemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	virtual bool UseItem( APlayerCharacter* PlayerCharacter ) const { return false; }
	virtual bool IsConsumedOnUse() const { return false; }
};
