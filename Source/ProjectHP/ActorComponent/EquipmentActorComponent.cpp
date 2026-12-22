#include "ActorComponent/EquipmentActorComponent.h"

#include "ActorComponent/PlayerAbilitySystemComponent.h"
#include "Character/CharacterEquipmentInfoDataAsset.h"
#include "Character/PlayerCharacter.h"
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
	const UCharacterEquipmentInfoDataAsset* CharacterEquipmentInfo = GetCharacterEquipmentInfo();
	if( CharacterEquipmentInfo == nullptr || EquipmentItemDataAsset == nullptr || FindEquippedInfo( EquipmentItemDataAsset->EquipSlotTag ) == nullptr )
		return false;

	//MJTODO : Inventory가 생기면 Main+Sub 갯수에 맞게 해제가 가능한지 체크 필요

	for( const FGameplayTag& UsableEquipmentType : CharacterEquipmentInfo->UsableEquipmentTypeList )
	{
		if( EquipmentItemDataAsset->EquipmentTypeTag.MatchesTag( UsableEquipmentType ) )
			return true;
	}

	return false;
}

bool UEquipmentActorComponent::CheckEquippedType( const FGameplayTag& EquipmentTypeTag ) const
{
	for( const FEquippedInfo& EquippedInfo : EquippedInfoList )
	{
		if( EquippedInfo.EquipmentItemDataAsset != nullptr && EquippedInfo.EquipmentItemDataAsset->EquipmentTypeTag.MatchesTag( EquipmentTypeTag ) )
			return true;
	}

	return false;
}

const UEquipmentItemDataAsset* UEquipmentActorComponent::FindEquipmentBySlot( const FGameplayTag& SlotTag ) const
{
	const FEquippedInfo* EquippedInfo = FindEquippedInfo( SlotTag );
	return EquippedInfo != nullptr ? EquippedInfo->EquipmentItemDataAsset : nullptr;
}

void UEquipmentActorComponent::InitializeComponent()
{
	Super::InitializeComponent();

	const UCharacterEquipmentInfoDataAsset* CharacterEquipmentInfo = GetCharacterEquipmentInfo();
	if( CharacterEquipmentInfo == nullptr )
		return;

	EquippedInfoList.SetNum( CharacterEquipmentInfo->SlotTagList.Num() );
	for( int32 SlotIndex = 0; SlotIndex < EquippedInfoList.Num(); ++SlotIndex )
		EquippedInfoList[SlotIndex].SlotTag = CharacterEquipmentInfo->SlotTagList[SlotIndex];
}

UPlayerAbilitySystemComponent* UEquipmentActorComponent::GetPlayerAbilitySystemComponent() const
{
	const APlayerCharacter* OwnerPlayerCharacter = Cast<APlayerCharacter>( GetOwner() );
	return OwnerPlayerCharacter != nullptr ? OwnerPlayerCharacter->GetPlayerAbilitySystemComponent() : nullptr;
}

const UCharacterEquipmentInfoDataAsset* UEquipmentActorComponent::GetCharacterEquipmentInfo() const
{
	const APlayerCharacter* OwnerPlayerCharacter = Cast<APlayerCharacter>( GetOwner() );
	return OwnerPlayerCharacter != nullptr ? OwnerPlayerCharacter->GetCharacterEquipmentInfo() : nullptr;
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
	UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = GetPlayerAbilitySystemComponent();
	if( PlayerAbilitySystemComponent == nullptr )
		return;

	PlayerAbilitySystemComponent->AddLooseGameplayTag( EquipmentItemDataAsset->EquipmentTypeTag );
}

void UEquipmentActorComponent::Unequip_RemoveEquipmentTypeTag( const UEquipmentItemDataAsset* EquipmentItemDataAsset )
{
	UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = GetPlayerAbilitySystemComponent();
	if( PlayerAbilitySystemComponent == nullptr )
		return;

	PlayerAbilitySystemComponent->RemoveLooseGameplayTag( EquipmentItemDataAsset->EquipmentTypeTag );
}

void UEquipmentActorComponent::Equip_ApplyStatEffect( FEquippedInfo& EquippedInfo )
{
	const TArray<FEquipmentStat>& StatList = EquippedInfo.EquipmentItemDataAsset->StatList;
	if( StatList.IsEmpty() )
		return;

	UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = GetPlayerAbilitySystemComponent();
	if( PlayerAbilitySystemComponent == nullptr )
		return;

	FGameplayEffectContextHandle EffectContext = PlayerAbilitySystemComponent->MakeEffectContext();
	EffectContext.AddSourceObject( EquippedInfo.EquipmentItemDataAsset );

	const FGameplayEffectSpecHandle EffectSpec = PlayerAbilitySystemComponent->MakeOutgoingSpec( UEquipmentStatGameplayEffect::StaticClass(), 1.0f, EffectContext );
	if( EffectSpec.IsValid() == false )
		return;

	for( const FGameplayModifierInfo& ModifierInfo : EffectSpec.Data->Def->Modifiers )
		EffectSpec.Data->SetSetByCallerMagnitude( UEquipmentStatGameplayEffect::GetSetByCallerName( ModifierInfo.Attribute ), 0.0f );

	for( const FEquipmentStat& Stat : StatList )
		EffectSpec.Data->SetSetByCallerMagnitude( UEquipmentStatGameplayEffect::GetSetByCallerName( Stat.Attribute ), Stat.Value );

	EquippedInfo.StatEffectHandle = PlayerAbilitySystemComponent->ApplyGameplayEffectSpecToSelf( *EffectSpec.Data );
}

void UEquipmentActorComponent::Unequip_RemoveStatEffect( FEquippedInfo& EquippedInfo )
{
	UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = GetPlayerAbilitySystemComponent();
	if( PlayerAbilitySystemComponent == nullptr )
		return;

	PlayerAbilitySystemComponent->RemoveActiveGameplayEffect( EquippedInfo.StatEffectHandle );
	EquippedInfo.StatEffectHandle.Invalidate();
}

void UEquipmentActorComponent::Equip_AttachEquipmentMesh( FEquippedInfo& EquippedInfo )
{
	const FEquipmentMeshInfo& MeshInfo = EquippedInfo.EquipmentItemDataAsset->MeshInfo;
	if( MeshInfo.StaticMesh == nullptr )
		return;

	APlayerCharacter* OwnerCharacter = Cast<APlayerCharacter>( GetOwner() );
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
