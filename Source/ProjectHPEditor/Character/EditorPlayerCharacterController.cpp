#include "EditorPlayerCharacterController.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "ProjectHP/Camera/PlayerCameraModeManager.h"
#include "Engine/HitResult.h"
#include "CollisionQueryParams.h"

void AEditorPlayerCharacterController::BeginPlay()
{
	Super::BeginPlay();
}

void AEditorPlayerCharacterController::DebugDraw( const FString& CategoryName )
{
	if( CategoryName == TEXT( "PlayerCamera" ) )
	{
		APlayerCameraModeManager* PlayerCameraModeManager = Cast<APlayerCameraModeManager>( PlayerCameraManager );
		PlayerCameraModeManager->ToggleDebugDrawSwitch();
	}
}