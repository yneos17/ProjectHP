#include "ActorComponent/AttackActorComponent.h"

#include "ActorComponent/EquipmentActorComponent.h"
#include "Character/GameCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/StaticMesh.h"
#include "Item/EquipmentItemDataAsset.h"

#if WITH_EDITOR
#include "DrawDebugHelpers.h"
#endif

UAttackActorComponent::UAttackActorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UAttackActorComponent::BeginPlay()
{
	Super::BeginPlay();

	const AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	if( OwnerCharacter == nullptr )
		return;

	// MJTODO TargetActorComponent도 추가?
	AddTickPrerequisiteComponent( OwnerCharacter->GetMesh() );
}

void UAttackActorComponent::AddWeaponAttack( const UObject* AttackObject, const FGameplayTag& EquipSlotTag, const float DamageRate )
{
	const AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	if( OwnerCharacter == nullptr )
		return;

	const FEquippedInfo* EquippedInfo = OwnerCharacter->GetEquipmentActorComponent()->FindEquippedInfo( EquipSlotTag );
	if( EquippedInfo == nullptr || EquippedInfo->EquipmentItemDataAsset == nullptr || EquippedInfo->MeshComponent == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "AddWeaponAttack을 호출했는데 Item 정보가 비정상적입니다." );
		return;
	}

	const UStaticMeshComponent* WeaponMeshComponent = EquippedInfo->MeshComponent;
	const UEquipmentItemTypeInfoDataAsset* EquipmentItemTypeInfo = EquippedInfo->EquipmentItemDataAsset->EquipmentItemTypeInfo;
	const UAttackPartInfoDataAsset* AttackPartInfo = EquipmentItemTypeInfo->AttackPartInfo;
	if( AttackPartInfo == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "[%#]의 AttackPartInfo가 없습니다.", EquipmentItemTypeInfo->GetName() );
		return;
	}

	if( WeaponMeshComponent->DoesSocketExist( AttackPartInfo->StartSocketName ) == false || WeaponMeshComponent->DoesSocketExist( AttackPartInfo->EndSocketName ) == false )
	{
		MJ_ASSERT_DEV( "김민진", false, "[%#]에 공격 소켓 [%#] 또는 [%#]이 없습니다.", WeaponMeshComponent->GetStaticMesh()->GetName(), AttackPartInfo->StartSocketName, AttackPartInfo->EndSocketName );
		return;
	}

	FActiveAttackInfo& ActiveAttackInfo = ActiveAttackInfoList.AddDefaulted_GetRef();
	ActiveAttackInfo.AttackKey = FObjectKey( AttackObject );
	ActiveAttackInfo.AttackMeshComponent = WeaponMeshComponent;
	ActiveAttackInfo.AttackPartInfo = AttackPartInfo;
	ActiveAttackInfo.PrevStartLocation = WeaponMeshComponent->GetSocketLocation( AttackPartInfo->StartSocketName );
	ActiveAttackInfo.PrevEndLocation = WeaponMeshComponent->GetSocketLocation( AttackPartInfo->EndSocketName );
	ActiveAttackInfo.DamageRate = DamageRate;

	SetComponentTickEnabled( true );
}

void UAttackActorComponent::ReserveRemoveWeaponAttack( const UObject* AttackObject )
{
	const FObjectKey AttackKey( AttackObject );
	for( FActiveAttackInfo& ActiveAttackInfo : ActiveAttackInfoList )
	{
		if( ActiveAttackInfo.AttackKey != AttackKey || ActiveAttackInfo.IsReservedRemove )
			continue;

		ActiveAttackInfo.IsReservedRemove = true;
		return;
	}
}

void UAttackActorComponent::TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction )
{
	Super::TickComponent( DeltaTime, TickType, ThisTickFunction );

	for( int32 Index = ActiveAttackInfoList.Num() - 1; Index >= 0; --Index )
	{
		if( UpdateWeaponAttack( ActiveAttackInfoList[ Index ] ) == false )
			ActiveAttackInfoList.RemoveAt( Index );
	}

	if( ActiveAttackInfoList.IsEmpty() )
		SetComponentTickEnabled( false );
}

bool UAttackActorComponent::UpdateWeaponAttack( FActiveAttackInfo& ActiveAttackInfo )
{
	const UMeshComponent* AttackMeshComponent = ActiveAttackInfo.AttackMeshComponent.Get();
	if( AttackMeshComponent == nullptr || ActiveAttackInfo.AttackPartInfo == nullptr )
		return false;

	const FVector StartLocation = AttackMeshComponent->GetSocketLocation( ActiveAttackInfo.AttackPartInfo->StartSocketName );
	const FVector EndLocation = AttackMeshComponent->GetSocketLocation( ActiveAttackInfo.AttackPartInfo->EndSocketName );

	OverlapWeaponAttack( ActiveAttackInfo, StartLocation, EndLocation );

	ActiveAttackInfo.PrevStartLocation = StartLocation;
	ActiveAttackInfo.PrevEndLocation = EndLocation;

	return ActiveAttackInfo.IsReservedRemove == false;
}

void UAttackActorComponent::OverlapWeaponAttack( FActiveAttackInfo& ActiveAttackInfo, const FVector& StartLocation, const FVector& EndLocation )
{
	const UWorld* World = GetWorld();
	if( World == nullptr )
		return;

	const FVector& PrevStartLocation = ActiveAttackInfo.PrevStartLocation;
	const FVector& PrevEndLocation = ActiveAttackInfo.PrevEndLocation;

	const FVector AttackVector = ( PrevEndLocation - PrevStartLocation ) + ( EndLocation - StartLocation );
	const FVector MoveVector = EndLocation - PrevEndLocation;
	const FMatrix BoxMatrix = MoveVector.IsNearlyZero() ? FRotationMatrix::MakeFromX( AttackVector ) : FRotationMatrix::MakeFromXY( AttackVector, MoveVector );
	const FQuat BoxRotation = BoxMatrix.ToQuat();

	const TArray<FVector, TInlineAllocator<4>> LocalPointList =
	{
		BoxRotation.UnrotateVector( PrevStartLocation ),
		BoxRotation.UnrotateVector( PrevEndLocation ),
		BoxRotation.UnrotateVector( StartLocation ),
		BoxRotation.UnrotateVector( EndLocation )
	};

	const FBox LocalBox = FBox( LocalPointList.GetData(), LocalPointList.Num() ).ExpandBy( ActiveAttackInfo.AttackPartInfo->Thickness );
	const FVector BoxCenter = BoxRotation.RotateVector( LocalBox.GetCenter() );

	const FCollisionObjectQueryParams ObjectQueryParams( ECC_Pawn );
	const FCollisionQueryParams QueryParams( SCENE_QUERY_STAT( WeaponAttack ), false, GetOwner() );

	TArray<FOverlapResult> OverlapResultList;
	World->OverlapMultiByObjectType( OverlapResultList, BoxCenter, BoxRotation, ObjectQueryParams, FCollisionShape::MakeBox( LocalBox.GetExtent() ), QueryParams );

	bool IsHit = false;
	for( const FOverlapResult& OverlapResult : OverlapResultList )
	{
		const UCapsuleComponent* TargetCapsuleComponent = Cast<UCapsuleComponent>( OverlapResult.GetComponent() );
		if( TargetCapsuleComponent == nullptr || ActiveAttackInfo.HitActorKeyList.Contains( FObjectKey( TargetCapsuleComponent->GetOwner() ) ) )
			continue;

		IsHit = true;
		ProcessWeaponAttackHit( ActiveAttackInfo, TargetCapsuleComponent->GetOwner() );
	}

#if WITH_EDITOR
	if( UGlobalVariable::Get()->Attack_DebugDrawAttackRange )
		DrawDebugBox( World, BoxCenter, LocalBox.GetExtent(), BoxRotation, IsHit ? FColor::Red : FColor::Green, false, 1.0f );
#endif
}

void UAttackActorComponent::ProcessWeaponAttackHit( FActiveAttackInfo& ActiveAttackInfo, AActor* HitActor )
{
	ActiveAttackInfo.HitActorKeyList.Add( FObjectKey( HitActor ) );

	AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	if( OwnerCharacter == nullptr )
		return;

	OwnerCharacter->AttackReact( Cast<AGameCharacter>( HitActor ), ActiveAttackInfo.DamageRate );
}
