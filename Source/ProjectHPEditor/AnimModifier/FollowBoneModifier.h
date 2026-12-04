#pragma once

#include "CoreMinimal.h"
#include "AnimationModifier.h"
#include "FollowBoneModifier.generated.h"

USTRUCT()
struct FFollowBoneInfo
{
	GENERATED_BODY()

	UPROPERTY( EditAnywhere, Category = "Modifier" )
	FName SourceBoneName;

	UPROPERTY( EditAnywhere, Category = "Modifier" )
	FName TargetBoneName;
};

UCLASS()
class PROJECTHPEDITOR_API UFollowBoneModifier : public UAnimationModifier
{
	GENERATED_BODY()

public:
	virtual void OnApply_Implementation( UAnimSequence* Animation ) override;

	UPROPERTY( EditAnywhere, Category = "Modifier" )
	TArray<FFollowBoneInfo> BoneInfoList;
};
