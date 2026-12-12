using UnrealBuildTool;
public class ArcaneChroniclesEditorTarget : TargetRules
{
    public ArcaneChroniclesEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("ArcaneChronicles");
    }
}
