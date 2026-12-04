#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ItemObject.generated.h"

class APlayerCharacter;
class UItemDataAsset;

UCLASS( BlueprintType )
class PROJECTHP_API UItemObject : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION( BlueprintCallable, Category = "Item" )
	bool UseItemObject( APlayerCharacter* PlayerCharacter );

	UFUNCTION( BlueprintPure, Category = "Item" )
	const UItemDataAsset* GetItemDataAsset() const { return ItemDataAsset; }

	UFUNCTION( BlueprintPure, Category = "Item" )
	uint64 GetStackCount() const { return StackCount; }

private:
	UPROPERTY()
	TObjectPtr<const UItemDataAsset> ItemDataAsset;

	UPROPERTY()
	uint64 StackCount = 0;
};
