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
}