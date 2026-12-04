#include "AnimModifier/BoneTrackUtil.h"

#include "Animation/AnimSequence.h"
#include "Animation/AnimData/IAnimationDataController.h"
#include "Animation/AnimData/IAnimationDataModel.h"

void BoneTrackUtil::BuildLocalPose( const UAnimSequence* Animation, const FReferenceSkeleton& RefSkeleton, TArray<TArray<FTransform>>& OutPose )
{
	const IAnimationDataModel* Model = Animation->GetDataModel();

	OutPose.Init( RefSkeleton.GetRefBonePose(), Model->GetNumberOfKeys() );

	TArray<FTransform> TrackTransformList;
	for( int32 BoneIndex = 0; BoneIndex < RefSkeleton.GetNum(); ++BoneIndex )
	{
		const FName BoneName = RefSkeleton.GetBoneName( BoneIndex );
		if( Model->IsValidBoneTrackName( BoneName ) == false )
			continue;

		TrackTransformList.Reset();
		Model->GetBoneTrackTransforms( BoneName, TrackTransformList );

		for( int32 Key = 0; Key < FMath::Min( TrackTransformList.Num(), OutPose.Num() ); ++Key )
			OutPose[Key][BoneIndex] = TrackTransformList[Key];
	}
}

FTransform BoneTrackUtil::GetComponentTransform( const FReferenceSkeleton& RefSkeleton, const TArray<FTransform>& LocalTransformList, int32 BoneIndex )
{
	FTransform Result = LocalTransformList[BoneIndex];
	for( int32 ParentIndex = RefSkeleton.GetParentIndex( BoneIndex ); ParentIndex != INDEX_NONE; ParentIndex = RefSkeleton.GetParentIndex( ParentIndex ) )
		Result = Result * LocalTransformList[ParentIndex];

	return Result;
}

void BoneTrackUtil::WriteBoneTracks( UAnimSequence* Animation, const FReferenceSkeleton& RefSkeleton, const TArray<TArray<FTransform>>& Pose, const TArray<int32>& BoneIndexList )
{
	const IAnimationDataModel* Model = Animation->GetDataModel();
	IAnimationDataController& Controller = Animation->GetController();

	IAnimationDataController::FScopedBracket ScopedBracket( Controller, INVTEXT( "Write Bone Tracks" ), false );

	for( const int32 BoneIndex : BoneIndexList )
	{
		const FName BoneName = RefSkeleton.GetBoneName( BoneIndex );
		if( Model->IsValidBoneTrackName( BoneName ) == false )
			Controller.AddBoneCurve( BoneName, false );

		TArray<FVector> PositionKeyList;
		TArray<FQuat> RotationKeyList;
		TArray<FVector> ScaleKeyList;
		for( const TArray<FTransform>& LocalTransformList : Pose )
		{
			PositionKeyList.Add( LocalTransformList[BoneIndex].GetLocation() );
			RotationKeyList.Add( LocalTransformList[BoneIndex].GetRotation().GetNormalized() );
			ScaleKeyList.Add( LocalTransformList[BoneIndex].GetScale3D() );
		}

		Controller.SetBoneTrackKeys( BoneName, PositionKeyList, RotationKeyList, ScaleKeyList, false );
	}

	Controller.CloseBracket( false );
}
