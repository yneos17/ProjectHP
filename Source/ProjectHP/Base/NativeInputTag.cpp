#include "NativeInputTag.h"

UE_DEFINE_GAMEPLAY_TAG( TAG_Input_Native_Move, "Input.Move" );
UE_DEFINE_GAMEPLAY_TAG( TAG_Input_Native_Jump, "Input.Jump" );
UE_DEFINE_GAMEPLAY_TAG( TAG_Input_Native_CameraRotate, "Input.CameraRotate" );
UE_DEFINE_GAMEPLAY_TAG( TAG_Input_Native_CameraZoom, "Input.CameraZoom" );
UE_DEFINE_GAMEPLAY_TAG( TAG_Input_Native_CameraLockOn, "Input.CameraLockOn" );

UE_DEFINE_GAMEPLAY_TAG( TAG_State_MoveBlock, "State.MoveBlock" );

#if WITH_EDITOR
UE_DEFINE_GAMEPLAY_TAG( TAG_Input_Editor_Native_Test01, "Input.Editor.Test01" );
#endif