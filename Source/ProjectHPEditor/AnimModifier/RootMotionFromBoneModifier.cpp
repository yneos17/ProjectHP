#include "AnimModifier/RootMotionFromBoneModifier.h"

#include "AnimModifier/BoneTrackUtil.h"
#include "Animation/AnimSequence.h"

void URootMotionFromBoneModifier::OnApply_Implementation( UAnimSequence* Animation )
{
	constexpr int32 RootBoneIndex = 0;

	const FReferenceSkeleton& RefSkeleton = Animation->GetSkeleton()->GetReferenceSkeleton();

	const int32 SourceBoneIndex = RefSkeleton.FindBoneIndex( SourceBoneName );
	if( SourceBoneIndex == INDEX_NONE || SourceBoneIndex == RootBoneIndex )
		return;

	TArray<int32> RootChildIndexList;
	for( int32 BoneIndex = 0; BoneIndex < RefSkeleton.GetNum(); ++BoneIndex )
	{
		if( RefSkeleton.GetParentIndex( BoneIndex ) == RootBoneIndex )
			RootChildIndexList.Add( BoneIndex );
	}

	TArray<TArray<FTransform>> Pose;
	BoneTrackUtil::BuildLocalPose( Animation, RefSkeleton, Pose );
	if( Pose.IsEmpty() )
		return;

	const FVector FirstSourceLocation = BoneTrackUtil::GetComponentTransform( RefSkeleton, Pose[0], SourceBoneIndex ).GetLocation();

	for( TArray<FTransform>& LocalTransformList : Pose )
	{
		FVector Delta = BoneTrackUtil::GetComponentTransform( RefSkeleton, LocalTransformList, SourceBoneIndex ).GetLocation() - FirstSourceLocation;
		Delta.Z = 0.0;

		const FTransform OldRoot = LocalTransformList[RootBoneIndex];
		LocalTransformList[RootBoneIndex].AddToTranslation( Delta );

		for( const int32 ChildIndex : RootChildIndexList )
			LocalTransformList[ChildIndex] = ( LocalTransformList[ChildIndex] * OldRoot ).GetRelativeTransform( LocalTransformList[RootBoneIndex] );
	}

	RootChildIndexList.Add( RootBoneIndex );
	BoneTrackUtil::WriteBoneTracks( Animation, RefSkeleton, Pose, RootChildIndexList );
}
