#include "GameCommon/HPGameMode.h"
#include "Character/PlayerCharacterController.h"
#include "Character/HPPlayerState.h"

#ifdef MJ_DEV
#include "Editor/EditorPlayerCharacterController.h"
#endif

AHPGameMode::AHPGameMode()
{
#ifdef MJ_DEV
	PlayerControllerClass = AEditorPlayerCharacterController::StaticClass();
#else
	PlayerControllerClass = APlayerCharacterController::StaticClass();
#endif

	PlayerStateClass = AHPPlayerState::StaticClass();
}