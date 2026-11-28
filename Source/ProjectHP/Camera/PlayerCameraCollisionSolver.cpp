#include "Camera/PlayerCameraCollisionSolver.h"
#include "Camera/PlayerCameraModeManager.h"

#include "CollisionQueryParams.h"
#include "Engine/HitResult.h"

FPlayerCameraCollisionSolver::FPlayerCameraCollisionSolver()
{
	__noop;
}

FPlayerCameraCollisionSolver::~FPlayerCameraCollisionSolver()
{
	__noop;
}

void FPlayerCameraCollisionSolver::SolvePlayerCameraCollision( UWorld* World, FPlayerCameraResult& InOutCameraResult )
{
	FRotator CameraRotation( InOutCameraResult.CameraPitch, InOutCameraResult.CameraYaw, 0.0f );
	FVector BackwardDir = -CameraRotation.Vector();

	FVector StartTrace = InOutCameraResult.PivotLocation;
	FVector EndTrace = InOutCameraResult.CameraLocation + ( BackwardDir * InOutCameraResult.ZoomDistance );

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;

	float CameraProbeRadius = 12.0f;
	FCollisionShape CollisionShape = FCollisionShape::MakeSphere( CameraProbeRadius );

	if( World->SweepSingleByChannel( HitResult, StartTrace, EndTrace, FQuat::Identity, ECC_Camera, CollisionShape, QueryParams ) )
		InOutCameraResult.CameraLocation = HitResult.Location;
	else
		InOutCameraResult.CameraLocation = EndTrace;

	// MJTODO : Overlap된 Actor 투명처리, AActor에 PhysicsData를 조회하여, CameraCollide가 False인 경우 충돌 무시(단, Overlap된 경우에는 충돌로 처리)
	// AActor 기본값 Collide로 두고, 여기서 Overlap이 아닌 경우 Ignore로 처리
}