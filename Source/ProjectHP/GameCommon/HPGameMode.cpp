#include "GameCommon/HPGameMode.h"
#include "Character/PlayerCharacterController.h"
#include "GameFramework/PlayerState.h"

AHPGameMode::AHPGameMode()
{
	PlayerControllerClass = APlayerCharacterController::StaticClass();
	PlayerStateClass = APlayerState::StaticClass();
}