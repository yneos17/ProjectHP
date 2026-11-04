#pragma once

#include "CoreMinimal.h"

struct FPlayerCameraResult;

class PROJECTHP_API FPlayerCameraCollisionSolver
{
public:
	FPlayerCameraCollisionSolver();
	~FPlayerCameraCollisionSolver();

	void SolvePlayerCameraCollision( UWorld* World, FPlayerCameraResult& InOutCameraResult );
};
