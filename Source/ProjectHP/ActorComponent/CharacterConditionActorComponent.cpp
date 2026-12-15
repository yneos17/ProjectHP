#include "CharacterConditionActorComponent.h"

#include "ActorComponent/PlayerAbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"

UCharacterConditionActorComponent::UCharacterConditionActorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UCharacterConditionActorComponent::PressedAbilityInputTag( const FGameplayTag& InputTag )
{
	if( InputTag.IsValid() == false )
		return;

	for( int32 Index = MaintainInputList.Num() - 1; Index >= 0; --Index )
	{
		if( MaintainInputList[Index].InputTag == InputTag )
			MaintainInputList.RemoveAt( Index );
	}

	FMaintainInputInfo& MaintainInputInfo = MaintainInputList.AddDefaulted_GetRef();
	MaintainInputInfo.InputTag = InputTag;
}

void UCharacterConditionActorComponent::PostBranchAction()
{
	MaintainInputList.Reset();
}

void UCharacterConditionActorComponent::TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction )
{
	Super::TickComponent( DeltaTime, TickType, ThisTickFunction );

	if( MaintainInputList.IsEmpty() )
		return;

	TickComponent_UpdateMaintainInput( DeltaTime );
	TickComponent_TryBranchActionAbility();
}

void UCharacterConditionActorComponent::TickComponent_UpdateMaintainInput( const float DeltaTime )
{
	const float MaintainInputTime = UGlobalVariable::Get()->Input_MaintainInputTime;

	for( int32 Index = MaintainInputList.Num() - 1; Index >= 0; --Index )
	{
		FMaintainInputInfo& MaintainInputInfo = MaintainInputList[Index];
		MaintainInputInfo.ElapsedTime += DeltaTime;

		if( MaintainInputInfo.ElapsedTime > MaintainInputTime )
			MaintainInputList.RemoveAt( Index );
	}
}

void UCharacterConditionActorComponent::TickComponent_TryBranchActionAbility()
{
	const APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>( GetOwner() );
	if( PlayerCharacter == nullptr )
		return;

	UPlayerAbilitySystemComponent* PlayerAbilitySystemComponent = PlayerCharacter->GetPlayerAbilitySystemComponent();
	if( PlayerAbilitySystemComponent == nullptr )
		return;

	for( int32 Index = MaintainInputList.Num() - 1; Index >= 0; --Index )
	{
		const FGameplayTag InputTag = MaintainInputList[Index].InputTag;
		if( PlayerAbilitySystemComponent->TryBranchActionAbility( InputTag ) )
			break;
	}
}
