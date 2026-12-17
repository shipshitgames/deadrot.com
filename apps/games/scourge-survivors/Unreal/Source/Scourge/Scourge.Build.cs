using UnrealBuildTool;

public class Scourge : ModuleRules
{
    public Scourge(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        bUseUnity = false;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "MediaAssets", "InputCore", "ProceduralMeshComponent" });
    }
}
