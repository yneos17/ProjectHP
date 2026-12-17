#include "PlayerInputActorComponent.h"

UPlayerInputActorComponent::UPlayerInputActorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPlayerInputActorComponent::AddInputInfo( const FGameplayTag& InputTag )
{
	if( InputTag.IsValid() == false )
		return;

	for( FBufferdInputInfo& MaintainInputInfo : BufferdInputInfoList )
	{
		if( MaintainInputInfo.InputTag == InputTag )
		{
			MaintainInputInfo.ElapsedTime = 0.0f;
			return;
		}
	}

	BufferdInputInfoList.Add( FBufferdInputInfo( InputTag ) );
}

void UPlayerInputActorComponent::PostBranchAction()
{
	BufferdInputInfoList.Reset();
}

bool UPlayerInputActorComponent::CheckHasInputTag( const FGameplayTag& CheckTargetTag ) const
{
	for( const FBufferdInputInfo& MaintainInputInfo : BufferdInputInfoList )
	{
		if( MaintainInputInfo.InputTag == CheckTargetTag )
			return true;
	}

	return false;
}

void UPlayerInputActorComponent::TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction )
{
	Super::TickComponent( DeltaTime, TickType, ThisTickFunction );

	if( BufferdInputInfoList.IsEmpty() )
		return;

	UpdateBufferdInputInfo( DeltaTime );
}

void UPlayerInputActorComponent::UpdateBufferdInputInfo( const float DeltaTime )
{
	const float BufferdInputTime = UGlobalVariable::Get()->Input_BufferdInputTime;

	for( int32 Index = BufferdInputInfoList.Num() - 1; Index >= 0; --Index )
	{
		FBufferdInputInfo& BufferdInputInfo = BufferdInputInfoList[Index];
		BufferdInputInfo.ElapsedTime += DeltaTime;

		if( BufferdInputInfo.ElapsedTime > BufferdInputTime )
			BufferdInputInfoList.RemoveAt( Index );
	}
}
