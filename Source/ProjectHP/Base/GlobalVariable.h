#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "GlobalVariable.generated.h"

UCLASS( Config = Game, DefaultConfig )
class PROJECTHP_API UGlobalVariable : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()

public:
	static const UGlobalVariable* Get() { return GetDefault<UGlobalVariable>(); }

public:
	UPROPERTY( EditAnywhere, Category = "Targeting" )
	float Targeting_DefaultMaxTargetSearchDistance = 3000.0f;
	UPROPERTY( EditAnywhere, Category = "Targeting" )
	FVector2D Targeting_DistanceCheckScoreDistanceRange = FVector2D( 150.0, 3000.0f );
	UPROPERTY( EditAnywhere, Category = "Targeting" )
	float Targeting_DistanceMaxScore = 30.0f;
	UPROPERTY( EditAnywhere, Category = "Targeting" )
	FVector2D Targeting_AngleCheckScoreAngleDegRange = FVector2D( 30.0f, 150.0f );
	UPROPERTY( EditAnywhere, Category = "Targeting" )
	float Targeting_AngleMaxScore = 30.0f;

	UPROPERTY( Config, EditAnywhere, Category = "Input" )
	int32 Input_DefaultMappingContextPriority = 0;
	UPROPERTY( Config, EditAnywhere, Category = "Input" )
	int32 Input_CharacterMappingContextPriority = 0;
	UPROPERTY( Config, EditAnywhere, Category = "Input" )
	int32 Input_CombinationMappingContextPriority = 100;
	UPROPERTY( Config, EditAnywhere, Category = "Input" )
	float Input_BufferdInputTime = 0.3f;
#if WITH_EDITORONLY_DATA
	UPROPERTY( Config, EditAnywhere, Category = "Input" )
	int32 Input_EditorMappingContextPriority = 99;
#endif

#if WITH_EDITORONLY_DATA
	UPROPERTY( Config, EditAnywhere, Category = "Attack" )
	bool Attack_DebugDrawAttackRange = false;
#endif
};
