#include "ActorComponent/EquipmentActorComponent.h"

#include "AbilitySystemComponent.h"
#include "Character/CharacterEquipmentInfoDataAsset.h"
#include "Character/GameCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameplayEffect.h"
#include "Item/EquipmentItemDataAsset.h"

UEquipmentActorComponent::UEquipmentActorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bWantsInitializeComponent = true;
}

bool UEquipmentActorComponent::Equip( const UEquipmentItemDataAsset* EquipmentItemDataAsset )
{
	if( CheckEquipable( EquipmentItemDataAsset ) == false )
		return false;

	FEquippedInfo* MainEquippedInfo = FindEquippedInfo( EquipmentItemDataAsset->EquipSlotTag );
	if( MainEquippedInfo->EquipmentItemDataAsset != nullptr )
		Unequip( MainEquippedInfo->EquipmentItemDataAsset );

	MainEquippedInfo->EquipmentItemDataAsset = EquipmentItemDataAsset;

	Equip_AddEquipmentTypeTag( EquipmentItemDataAsset );
	Equip_ApplyStatEffect( *MainEquippedInfo );
	Equip_AttachEquipmentMesh( *MainEquippedInfo );

	return true;
}

bool UEquipmentActorComponent::Unequip( const UEquipmentItemDataAsset* EquipmentItemDataAsset )
{
	if( EquipmentItemDataAsset == nullptr )
		return false;

	FEquippedInfo* MainEquippedInfo = FindEquippedInfo( EquipmentItemDataAsset->EquipSlotTag );
	if( MainEquippedInfo == nullptr || MainEquippedInfo->EquipmentItemDataAsset != EquipmentItemDataAsset )
		return false;

	Unequip_RemoveEquipmentTypeTag( EquipmentItemDataAsset );
	Unequip_RemoveStatEffect( *MainEquippedInfo );
	DestroyEquipmentMesh( *MainEquippedInfo );

	MainEquippedInfo->EquipmentItemDataAsset = nullptr;

	return true;
}

bool UEquipmentActorComponent::CheckEquipable( const UEquipmentItemDataAsset* EquipmentItemDataAsset ) const
{
	const AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	const UCharacterEquipmentInfoDataAsset* CharacterEquipmentInfo = OwnerCharacter != nullptr ? OwnerCharacter->GetCharacterEquipmentInfo() : nullptr;
	if( CharacterEquipmentInfo == nullptr || EquipmentItemDataAsset == nullptr || FindEquippedInfo( EquipmentItemDataAsset->EquipSlotTag ) == nullptr )
		return false;

	if( EquipmentItemDataAsset->EquipmentItemTypeInfo == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "[%#]의 EquipmentItemTypeInfo가 없습니다.", EquipmentItemDataAsset->GetName() );
		return false;
	}

	//MJTODO : Inventory가 생기면 Main+Sub 갯수에 맞게 해제가 가능한지 체크 필요

	for( const FGameplayTag& UsableEquipmentType : CharacterEquipmentInfo->UsableEquipmentTypeList )
	{
		if( EquipmentItemDataAsset->EquipmentItemTypeInfo->EquipmentTypeTag.MatchesTag( UsableEquipmentType ) )
			return true;
	}

	return false;
}

bool UEquipmentActorComponent::CheckEquippedType( const FGameplayTag& EquipmentTypeTag ) const
{
	for( const FEquippedInfo& EquippedInfo : EquippedInfoList )
	{
		if( EquippedInfo.EquipmentItemDataAsset != nullptr && EquippedInfo.EquipmentItemDataAsset->EquipmentItemTypeInfo->EquipmentTypeTag.MatchesTag( EquipmentTypeTag ) )
			return true;
	}

	return false;
}

void UEquipmentActorComponent::InitializeComponent()
{
	Super::InitializeComponent();

	const AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	const UCharacterEquipmentInfoDataAsset* CharacterEquipmentInfo = OwnerCharacter != nullptr ? OwnerCharacter->GetCharacterEquipmentInfo() : nullptr;
	if( CharacterEquipmentInfo == nullptr )
		return;

	EquippedInfoList.SetNum( CharacterEquipmentInfo->SlotTagList.Num() );
	for( int32 SlotIndex = 0; SlotIndex < EquippedInfoList.Num(); ++SlotIndex )
		EquippedInfoList[SlotIndex].SlotTag = CharacterEquipmentInfo->SlotTagList[SlotIndex];
}

FEquippedInfo* UEquipmentActorComponent::FindEquippedInfo( const FGameplayTag& SlotTag )
{
	for( FEquippedInfo& EquippedInfo : EquippedInfoList )
	{
		if( EquippedInfo.SlotTag == SlotTag )
			return &EquippedInfo;
	}

	return nullptr;
}

const FEquippedInfo* UEquipmentActorComponent::FindEquippedInfo( const FGameplayTag& SlotTag ) const
{
	for( const FEquippedInfo& EquippedInfo : EquippedInfoList )
	{
		if( EquippedInfo.SlotTag == SlotTag )
			return &EquippedInfo;
	}

	return nullptr;
}

void UEquipmentActorComponent::Equip_AddEquipmentTypeTag( const UEquipmentItemDataAsset* EquipmentItemDataAsset )
{
	const AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	UAbilitySystemComponent* AbilitySystemComponent = OwnerCharacter != nullptr ? OwnerCharacter->GetAbilitySystemComponent() : nullptr;
	if( AbilitySystemComponent == nullptr )
		return;

	AbilitySystemComponent->AddLooseGameplayTag( EquipmentItemDataAsset->EquipmentItemTypeInfo->EquipmentTypeTag );
}

void UEquipmentActorComponent::Unequip_RemoveEquipmentTypeTag( const UEquipmentItemDataAsset* EquipmentItemDataAsset )
{
	const AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	UAbilitySystemComponent* AbilitySystemComponent = OwnerCharacter != nullptr ? OwnerCharacter->GetAbilitySystemComponent() : nullptr;
	if( AbilitySystemComponent == nullptr )
		return;

	AbilitySystemComponent->RemoveLooseGameplayTag( EquipmentItemDataAsset->EquipmentItemTypeInfo->EquipmentTypeTag );
}

void UEquipmentActorComponent::Equip_ApplyStatEffect( FEquippedInfo& EquippedInfo )
{
	const TArray<FEquipmentStat>& StatList = EquippedInfo.EquipmentItemDataAsset->StatList;
	if( StatList.IsEmpty() )
		return;

	const AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	UAbilitySystemComponent* AbilitySystemComponent = OwnerCharacter != nullptr ? OwnerCharacter->GetAbilitySystemComponent() : nullptr;
	if( AbilitySystemComponent == nullptr )
		return;

	FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
	EffectContext.AddSourceObject( EquippedInfo.EquipmentItemDataAsset );

	const FGameplayEffectSpecHandle EffectSpec = AbilitySystemComponent->MakeOutgoingSpec( UEquipmentStatGameplayEffect::StaticClass(), 1.0f, EffectContext );
	if( EffectSpec.IsValid() == false )
		return;

	for( const FGameplayModifierInfo& ModifierInfo : EffectSpec.Data->Def->Modifiers )
		EffectSpec.Data->SetSetByCallerMagnitude( UEquipmentStatGameplayEffect::GetSetByCallerName( ModifierInfo.Attribute ), 0.0f );

	for( const FEquipmentStat& Stat : StatList )
		EffectSpec.Data->SetSetByCallerMagnitude( UEquipmentStatGameplayEffect::GetSetByCallerName( Stat.Attribute ), Stat.Value );

	EquippedInfo.StatEffectHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf( *EffectSpec.Data );
}

void UEquipmentActorComponent::Unequip_RemoveStatEffect( FEquippedInfo& EquippedInfo )
{
	const AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	UAbilitySystemComponent* AbilitySystemComponent = OwnerCharacter != nullptr ? OwnerCharacter->GetAbilitySystemComponent() : nullptr;
	if( AbilitySystemComponent == nullptr )
		return;

	AbilitySystemComponent->RemoveActiveGameplayEffect( EquippedInfo.StatEffectHandle );
	EquippedInfo.StatEffectHandle.Invalidate();
}

void UEquipmentActorComponent::Equip_AttachEquipmentMesh( FEquippedInfo& EquippedInfo )
{
	const FEquipmentMeshInfo& MeshInfo = EquippedInfo.EquipmentItemDataAsset->MeshInfo;
	if( MeshInfo.StaticMesh == nullptr )
		return;

	AGameCharacter* OwnerCharacter = GetOwner<AGameCharacter>();
	if( OwnerCharacter == nullptr )
		return;

	UStaticMeshComponent* MeshComponent = NewObject<UStaticMeshComponent>( OwnerCharacter );
	MeshComponent->SetStaticMesh( MeshInfo.StaticMesh );
	MeshComponent->SetCollisionProfileName( UCollisionProfile::NoCollision_ProfileName );
	MeshComponent->SetGenerateOverlapEvents( false );
	MeshComponent->CanCharacterStepUpOn = ECB_No;
	MeshComponent->SetupAttachment( OwnerCharacter->GetMesh(), MeshInfo.AttachSocketName );
	MeshComponent->RegisterComponent();

	EquippedInfo.MeshComponent = MeshComponent;
}

void UEquipmentActorComponent::DestroyEquipmentMesh( FEquippedInfo& EquippedInfo )
{
	if( IsValid( EquippedInfo.MeshComponent ) )
		EquippedInfo.MeshComponent->DestroyComponent();

	EquippedInfo.MeshComponent = nullptr;
}
