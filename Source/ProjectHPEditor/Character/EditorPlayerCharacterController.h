#pragma once

#include "CoreMinimal.h"
#include "ProjectHP/Character/PlayerCharacterController.h"
#include "EditorPlayerCharacterController.generated.h"

UCLASS()
class PROJECTHPEDITOR_API AEditorPlayerCharacterController : public APlayerCharacterController
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;

    UFUNCTION(Exec)
    void DebugDraw( const FString& CategoryName );
};