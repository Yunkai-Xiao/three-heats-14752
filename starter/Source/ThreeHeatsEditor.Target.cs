using UnrealBuildTool;

public class ThreeHeatsEditorTarget : TargetRules
{
    public ThreeHeatsEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("ThreeHeats");
    }
}
