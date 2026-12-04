#include "Modules/ModuleManager.h"

#include "GameCommon/TypedGameplayTag.h"
#include "GameplayTagsEditorModule.h"
#include "PropertyEditorModule.h"

class FProjectHPEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	void RegisterTypedGameplayTagCustomization( FPropertyEditorModule& PropertyEditorModule, const UScriptStruct* TypedGameplayTagStruct );

	TArray<FName> TypedGameplayTagNameList;
};

void FProjectHPEditorModule::StartupModule()
{
	FPropertyEditorModule& PropertyEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>( TEXT( "PropertyEditor" ) );

	RegisterTypedGameplayTagCustomization( PropertyEditorModule, FEquipSlotTag::StaticStruct() );
	RegisterTypedGameplayTagCustomization( PropertyEditorModule, FEquipmentTypeTag::StaticStruct() );
}

void FProjectHPEditorModule::ShutdownModule()
{
	FPropertyEditorModule* PropertyEditorModule = FModuleManager::GetModulePtr<FPropertyEditorModule>( TEXT( "PropertyEditor" ) );
	if( PropertyEditorModule != nullptr )
	{
		for( const FName& TypedGameplayTagName : TypedGameplayTagNameList )
			PropertyEditorModule->UnregisterCustomPropertyTypeLayout( TypedGameplayTagName );
	}

	TypedGameplayTagNameList.Reset();
}

void FProjectHPEditorModule::RegisterTypedGameplayTagCustomization( FPropertyEditorModule& PropertyEditorModule, const UScriptStruct* TypedGameplayTagStruct )
{
	const FName TypedGameplayTagName = TypedGameplayTagStruct->GetFName();

	PropertyEditorModule.RegisterCustomPropertyTypeLayout( TypedGameplayTagName, FOnGetPropertyTypeCustomizationInstance::CreateStatic( &FGameplayTagCustomizationPublic::MakeInstance ) );
	TypedGameplayTagNameList.Add( TypedGameplayTagName );
}

IMPLEMENT_MODULE( FProjectHPEditorModule, ProjectHPEditor );
