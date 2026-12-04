#pragma once

#include "CoreMinimal.h"
#include "AnimationModifier.h"
#include "RootMotionFromBoneModifier.generated.h"

UCLASS()
class PROJECTHPEDITOR_API URootMotionFromBoneModifier : public UAnimationModifier
{
	GENERATED_BODY()

public:
	virtual void OnApply_Implementation( UAnimSequence* Animation ) override;

	UPROPERTY( EditAnywhere, Category = "Modifier" )
	FName SourceBoneName;
};
