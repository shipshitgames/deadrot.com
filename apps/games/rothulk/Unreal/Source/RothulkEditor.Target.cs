using UnrealBuildTool;

public class RothulkEditorTarget : TargetRules
{
    public RothulkEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Rothulk");
    }
}
