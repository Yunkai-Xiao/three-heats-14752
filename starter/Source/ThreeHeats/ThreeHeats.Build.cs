using UnrealBuildTool;

public class ThreeHeats : ModuleRules
{
    public ThreeHeats(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", "CoreUObject", "Engine", "InputCore", "SlateCore", "Slate", "AudioMixer"
        });
    }
}
