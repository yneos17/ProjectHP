#include "Character/GameCharacter.h"

#include "AbilitySystemComponent.h"
#include "ActorComponent/AttackActorComponent.h"
#include "ActorComponent/EquipmentActorComponent.h"
#include "Character/CharacterAttributeSet.h"
#include "Character/CharacterStatDataAsset.h"
#include "Components/CapsuleComponent.h"

AGameCharacter::AGameCharacter()
{
	CharacterAttributeSet = CreateDefaultSubobject<UCharacterAttributeSet>( TEXT( "CharacterAttributeSet" ) );
	AttackActorComponent = CreateDefaultSubobject<UAttackActorComponent>( TEXT( "AttackActorComponent" ) );
	EquipmentActorComponent = CreateDefaultSubobject<UEquipmentActorComponent>( TEXT( "EquipmentActorComponent" ) );
}

void AGameCharacter::BeginPlay()
{
	InitCharacterStat();

	Super::BeginPlay();
}

void AGameCharacter::InitCharacterStat()
{
	if( CharacterStat == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "[%#]의 CharacterStat이 없습니다.", GetName() );
		return;
	}

	CharacterAttributeSet->InitMaxHealthPoint( CharacterStat->MaxHealthPoint );
	CharacterAttributeSet->InitHealthPoint( CharacterStat->MaxHealthPoint );
	CharacterAttributeSet->InitAttackPoint( CharacterStat->AttackPoint );
}

void AGameCharacter::AttackReact( AGameCharacter* TargetCharacter, const float DamageRate )
{
	if( TargetCharacter == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "TargetCharacter가 nullptr입니다." );
		return;
	}

	AttackReact_ApplyDamage( TargetCharacter, DamageRate );
}

void AGameCharacter::AttackReact_ApplyDamage( AGameCharacter* TargetCharacter, const float DamageRate )
{
	UAbilitySystemComponent* AbilitySystemComponent = GetAbilitySystemComponent();
	if( AbilitySystemComponent == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "공격자 [%#]의 AbilitySystemComponent가 없습니다.", GetName() );
		return;
	}

	UAbilitySystemComponent* TargetAbilitySystemComponent = TargetCharacter->GetAbilitySystemComponent();
	if( TargetAbilitySystemComponent == nullptr )
	{
		MJ_ASSERT_DEV( "김민진", false, "대상 [%#]의 AbilitySystemComponent가 없습니다.", TargetCharacter->GetName() );
		return;
	}

	const FGameplayEffectSpecHandle EffectSpec = AbilitySystemComponent->MakeOutgoingSpec( UDamageGameplayEffect::StaticClass(), 1.0f, AbilitySystemComponent->MakeEffectContext() );
	if( EffectSpec.IsValid() == false )
		return;

	EffectSpec.Data->SetSetByCallerMagnitude( UDamageGameplayEffect::GetDamageSetByCallerName(), -CharacterAttributeSet->GetAttackPoint() * DamageRate );
	AbilitySystemComponent->ApplyGameplayEffectSpecToTarget( *EffectSpec.Data, TargetAbilitySystemComponent );
}

FVector AGameCharacter::GetActorTopLocation() const
{
	FVector ActorBottomLocation = GetActorLocation();

	const float HalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	ActorBottomLocation.Z += HalfHeight;

	return ActorBottomLocation;
}

FVector AGameCharacter::GetActorBottomLocation() const
{
	FVector ActorBottomLocation = GetActorLocation();

	const float HalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	ActorBottomLocation.Z -= HalfHeight;

	return ActorBottomLocation;
}