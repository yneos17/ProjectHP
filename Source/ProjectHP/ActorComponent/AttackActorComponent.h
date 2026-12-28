#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "UObject/ObjectKey.h"
#include "AttackActorComponent.generated.h"

class UMeshComponent;

UCLASS()
class PROJECTHP_API UAttackPartInfoDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY( EditDefaultsOnly )
	FName StartSocketName;

	UPROPERTY( EditDefaultsOnly )
	FName EndSocketName;

	UPROPERTY( EditDefaultsOnly )
	float Thickness = 0.0f;
};

struct FActiveAttackInfo
{
	FObjectKey AttackKey;
	TWeakObjectPtr<const UMeshComponent> AttackMeshComponent;
	TWeakObjectPtr<const UAttackPartInfoDataAsset> AttackPartInfo;
	FVector PrevStartLocation = FVector::ZeroVector;
	FVector PrevEndLocation = FVector::ZeroVector;
	float DamageRate = 0.0f;
	TSet<FObjectKey> HitActorKeyList;
	bool IsReservedRemove = false;
};

UCLASS()
class PROJECTHP_API UAttackActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAttackActorComponent();

	void AddWeaponAttack( const UObject* AttackObject, const FGameplayTag& EquipSlotTag, const float DamageRate );
	void ReserveRemoveWeaponAttack( const UObject* AttackObject );

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction ) override;

private:
	bool UpdateWeaponAttack( FActiveAttackInfo& ActiveAttackInfo );
	void OverlapWeaponAttack( FActiveAttackInfo& ActiveAttackInfo, const FVector& StartLocation, const FVector& EndLocation );
	void ProcessWeaponAttackHit( FActiveAttackInfo& ActiveAttackInfo, AActor* HitActor );

private:
	TArray<FActiveAttackInfo> ActiveAttackInfoList;
};
