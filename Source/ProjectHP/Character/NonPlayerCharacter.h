#pragma once

#include "CoreMinimal.h"
#include "GameCharacter.h"
#include "NonPlayerCharacter.generated.h"

UCLASS()
class PROJECTHP_API ANonPlayerCharacter : public AGameCharacter
{
	GENERATED_BODY()

public:
	ANonPlayerCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return AbilitySystemComponent; }

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick( float DeltaTime ) override;
	virtual void SetupPlayerInputComponent( class UInputComponent* PlayerInputComponent ) override;

	UFUNCTION( BlueprintCallable, Category = "Patrol Movement" )
	void TestMoveForwardAndBack( const float Distance ); // MJTODO Test

	UFUNCTION( BlueprintCallable, Category = "Patrol Movement" )
	void TestMoveCircle( const float Radius ); // MJTODO Test

protected:
	UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "Patrol Movement" )
	float MoveSpeed = 300.0f; // MJTODO Test

private:
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	FVector TestMoveStartLocation;
	FVector TestMoveStartForwardVector;
	FVector TestMoveStartRightVector;
};
