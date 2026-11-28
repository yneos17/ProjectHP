#include "HPPlayerState.h"

#include "PlayerAbilitySystemComponent.h"

AHPPlayerState::AHPPlayerState()
{
	PlayerAbilitySystemComponent = CreateDefaultSubobject<UPlayerAbilitySystemComponent>( TEXT( "PlayerAbilitySystemComponent" ) );
}

UPlayerAbilitySystemComponent* AHPPlayerState::GetPlayerAbilitySystemComponent() const
{
	return PlayerAbilitySystemComponent;
}