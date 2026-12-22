#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UObject/Object.h"
#include "Condition.generated.h"

class AActor;

enum class EConditionResult : uint8
{
	False,
	True,
	Error,
};

UCLASS( Abstract, EditInlineNew, DefaultToInstanced )
class PROJECTHP_API UCondition : public UObject
{
	GENERATED_BODY()

public:
	virtual EConditionResult CheckCondition( const AActor* OwnerActor ) const { return EConditionResult::Error; }
};

UCLASS( meta = ( DisplayName = "And" ) )
class PROJECTHP_API UCondition_And : public UCondition
{
	GENERATED_BODY()

public:
	virtual EConditionResult CheckCondition( const AActor* OwnerActor ) const override;

private:
	UPROPERTY( EditDefaultsOnly, Instanced )
	TArray<TObjectPtr<UCondition>> ConditionList;
};

UCLASS( meta = ( DisplayName = "Or" ) )
class PROJECTHP_API UCondition_Or : public UCondition
{
	GENERATED_BODY()

public:
	virtual EConditionResult CheckCondition( const AActor* OwnerActor ) const override;

private:
	UPROPERTY( EditDefaultsOnly, Instanced )
	TArray<TObjectPtr<UCondition>> ConditionList;
};

UCLASS( meta = ( DisplayName = "Not" ) )
class PROJECTHP_API UCondition_Not : public UCondition
{
	GENERATED_BODY()

public:
	virtual EConditionResult CheckCondition( const AActor* OwnerActor ) const override;

private:
	UPROPERTY( EditDefaultsOnly, Instanced )
	TObjectPtr<UCondition> Condition;
};

UCLASS( meta = ( DisplayName = "Tag" ) )
class PROJECTHP_API UCondition_Tag : public UCondition
{
	GENERATED_BODY()

public:
	virtual EConditionResult CheckCondition( const AActor* OwnerActor ) const override;

private:
	UPROPERTY( EditDefaultsOnly )
	FGameplayTag Tag;
};

UCLASS( meta = ( DisplayName = "EquipType" ) )
class PROJECTHP_API UCondition_EquipType : public UCondition
{
	GENERATED_BODY()

public:
	virtual EConditionResult CheckCondition( const AActor* OwnerActor ) const override;

private:
	UPROPERTY( EditDefaultsOnly, meta = ( Categories = "Equipment.Type" ) )
	FGameplayTag EquipmentTypeTag;
};
