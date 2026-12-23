#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameCharacter.generated.h"

class UAbilitySystemComponent;

UCLASS()
class PROJECTHP_API AGameCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AGameCharacter() = default;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const { return nullptr; }

	FVector GetActorTopLocation() const;
	FVector GetActorBottomLocation() const;
};
