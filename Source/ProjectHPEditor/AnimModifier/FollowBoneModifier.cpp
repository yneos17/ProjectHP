#include "AnimModifier/FollowBoneModifier.h"

#include "AnimModifier/BoneTrackUtil.h"
#include "Animation/AnimSequence.h"

void UFollowBoneModifier::OnApply_Implementation( UAnimSequence* Animation )
{
	const FReferenceSkeleton& ReferenceSkeleton = Animation->GetSkeleton()->GetReferenceSkeleton();

	TArray<TPair<int32, int32>> IndexPairList;
	for( const FFollowBoneInfo& BonePair : BoneInfoList )
	{
		const int32 SourceIndex = ReferenceSkeleton.FindBoneIndex( BonePair.SourceBoneName );
		const int32 TargetIndex = ReferenceSkeleton.FindBoneIndex( BonePair.TargetBoneName );
		if( SourceIndex != INDEX_NONE && TargetIndex != INDEX_NONE && SourceIndex != TargetIndex )
			IndexPairList.Emplace( SourceIndex, TargetIndex );
	}

	if( IndexPairList.IsEmpty() )
		return;

	IndexPairList.Sort( []( const TPair<int32, int32>& A, const TPair<int32, int32>& B ) { return A.Value < B.Value; } );

	TArray<TArray<FTransform>> Pose;
	BoneTrackUtil::BuildLocalPose( Animation, ReferenceSkeleton, Pose );

	for( TArray<FTransform>& LocalTransformList : Pose )
	{
		for( const TPair<int32, int32>& IndexPair : IndexPairList )
		{
			const FTransform Source = BoneTrackUtil::GetComponentTransform( ReferenceSkeleton, LocalTransformList, IndexPair.Key );
			const int32 ParentIndex = ReferenceSkeleton.GetParentIndex( IndexPair.Value );

			LocalTransformList[IndexPair.Value] = ( ParentIndex == INDEX_NONE ) ? Source : Source.GetRelativeTransform( BoneTrackUtil::GetComponentTransform( ReferenceSkeleton, LocalTransformList, ParentIndex ) );
		}
	}

	TArray<int32> TargetIndexList;
	for( const TPair<int32, int32>& IndexPair : IndexPairList )
		TargetIndexList.Add( IndexPair.Value );

	BoneTrackUtil::WriteBoneTracks( Animation, ReferenceSkeleton, Pose, TargetIndexList );
}
