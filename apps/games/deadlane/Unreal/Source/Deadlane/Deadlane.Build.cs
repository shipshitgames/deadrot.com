using UnrealBuildTool;

public class Deadlane : ModuleRules
{
    public Deadlane(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        bUseUnity = false;
        RuntimeDependencies.Add("$(ProjectDir)/Build/IOS/Resources/Graphics/LaunchScreenIOS.png", StagedFileType.UFS);
        PrivateIncludePaths.Add(System.IO.Path.GetFullPath(System.IO.Path.Combine(ModuleDirectory, "../../../../../../packages/iphone")));
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "SlateCore" });
    }
}
