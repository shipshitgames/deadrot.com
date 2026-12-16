using UnrealBuildTool;

public class ScourgeEditorTarget : TargetRules
{
    public ScourgeEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Scourge");
    }
}
