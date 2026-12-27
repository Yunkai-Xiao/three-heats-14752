using UnrealBuildTool;

public class ThreeHeatsTarget : TargetRules
{
    public ThreeHeatsTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("ThreeHeats");
    }
}
