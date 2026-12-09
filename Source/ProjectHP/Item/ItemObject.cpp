#include "Item/ItemObject.h"

#include "Character/PlayerCharacter.h"
#include "Item/ItemDataAsset.h"

bool UItemObject::UseItemObject( APlayerCharacter* PlayerCharacter )
{
	if( PlayerCharacter == nullptr )
		return false;

	if( ItemDataAsset == nullptr || StackCount <= 0 )
		return false;

	if( ItemDataAsset->UseItem( PlayerCharacter ) == false )
		return false;

	if( ItemDataAsset->IsConsumedOnUse() )
		--StackCount;

	return true;
}
