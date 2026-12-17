using UnrealBuildTool;

public class DeadlaneEditorTarget : TargetRules
{
    public DeadlaneEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Deadlane");
    }
}
