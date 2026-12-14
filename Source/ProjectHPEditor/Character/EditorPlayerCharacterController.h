#pragma once

#include "CoreMinimal.h"
#include "ProjectHP/Character/PlayerCharacterController.h"
#include "EditorPlayerCharacterController.generated.h"

struct FInputActionValue;

class UInputConfigDataAsset;
class UInputMappingContext;

UCLASS()
class PROJECTHPEDITOR_API AEditorPlayerCharacterController : public APlayerCharacterController
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    virtual void PlayerTick( float DeltaTime ) override;

    UFUNCTION( Exec )
    void DebugDraw( const FString& CategoryName );

private:
    void HandleTestKey01Input( const FInputActionValue& Value );
    void DebugDrawAction();

protected:
    UPROPERTY( EditDefaultsOnly, Category = "Input" )
	TObjectPtr<const UInputConfigDataAsset> EditorInputConfig;

    UPROPERTY( EditDefaultsOnly, BlueprintReadOnly, Category = "Input" )
	TObjectPtr<const UInputMappingContext> EditorInputMappingContext;

private:
    bool IsDebugDrawAction = false;
};
