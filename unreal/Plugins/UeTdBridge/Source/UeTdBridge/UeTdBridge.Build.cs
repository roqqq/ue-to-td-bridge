using UnrealBuildTool;

public class UeTdBridge : ModuleRules
{
    public UeTdBridge(ReadOnlyTargetRules Target) : base(Target)
    {
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "OSC" });
    }
}
