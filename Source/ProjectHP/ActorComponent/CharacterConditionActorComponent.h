#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "CharacterConditionActorComponent.generated.h"

struct FMaintainInputInfo
{
	FGameplayTag InputTag;
	float ElapsedTime = 0.0f;
};

UCLASS()
class PROJECTHP_API UCharacterConditionActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCharacterConditionActorComponent();

	void PressedAbilityInputTag( const FGameplayTag& InputTag );
	void PostBranchAction();

private:
	virtual void TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction ) override;

	void TickComponent_UpdateMaintainInput( const float DeltaTime );
	void TickComponent_TryBranchActionAbility();

private:
	TArray<FMaintainInputInfo> MaintainInputList;
};
