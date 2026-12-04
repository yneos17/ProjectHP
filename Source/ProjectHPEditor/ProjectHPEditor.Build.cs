using UnrealBuildTool;

public class ProjectHPEditor : ModuleRules
{
	public ProjectHPEditor( ReadOnlyTargetRules Target ) : base( Target )
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivatePCHHeaderFile = "EditorPch.h";

		PublicIncludePaths.Add( ModuleDirectory );

		PublicDependencyModuleNames.AddRange( new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"AnimationModifiers",
			"AnimationBlueprintLibrary",
			"ProjectHP",
		} );

		PrivateDependencyModuleNames.AddRange( new string[]
		{
			"GameplayTags",
			"GameplayTagsEditor",
			"PropertyEditor",
		} );
	}
}
