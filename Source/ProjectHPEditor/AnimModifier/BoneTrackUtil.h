#pragma once

#include "CoreMinimal.h"

class UAnimSequence;
struct FReferenceSkeleton;

namespace BoneTrackUtil
{
	void BuildLocalPose( const UAnimSequence* Animation, const FReferenceSkeleton& RefSkeleton, TArray<TArray<FTransform>>& OutPose );
	FTransform GetComponentTransform( const FReferenceSkeleton& RefSkeleton, const TArray<FTransform>& LocalTransformList, int32 BoneIndex );
	void WriteBoneTracks( UAnimSequence* Animation, const FReferenceSkeleton& RefSkeleton, const TArray<TArray<FTransform>>& Pose, const TArray<int32>& BoneIndexList );
}
