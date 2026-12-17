#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "PlayerInputActorComponent.generated.h"

struct FBufferdInputInfo
{
	explicit FBufferdInputInfo( const FGameplayTag& InInputTag ) : InputTag( InInputTag ) {}

	FGameplayTag InputTag;
	float ElapsedTime = 0.0f;
};

UCLASS()
class PROJECTHP_API UPlayerInputActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerInputActorComponent();

	void AddInputInfo( const FGameplayTag& InputTag );
	void PostBranchAction();
	bool CheckHasInputTag( const FGameplayTag& CheckTargetTag ) const;

private:
	virtual void TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction ) override;

	void UpdateBufferdInputInfo( const float DeltaTime );

private:
	TArray<FBufferdInputInfo> BufferdInputInfoList;
};
