using UnrealBuildTool;

public class DeadlaneTarget : TargetRules
{
    public DeadlaneTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Deadlane");
    }
}
