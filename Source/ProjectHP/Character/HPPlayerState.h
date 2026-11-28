#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "HPPlayerState.generated.h"

class UPlayerAbilitySystemComponent;

UCLASS()
class PROJECTHP_API AHPPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AHPPlayerState();

	UPlayerAbilitySystemComponent* GetPlayerAbilitySystemComponent() const;

private:
	UPROPERTY()
	TObjectPtr<UPlayerAbilitySystemComponent> PlayerAbilitySystemComponent;
};