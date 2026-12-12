using UnrealBuildTool;
public class ArcaneChroniclesTarget : TargetRules
{
    public ArcaneChroniclesTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("ArcaneChronicles");
    }
}
