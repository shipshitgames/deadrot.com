using UnrealBuildTool;

public class PactfallEditorTarget : TargetRules
{
    public PactfallEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Pactfall");
    }
}
