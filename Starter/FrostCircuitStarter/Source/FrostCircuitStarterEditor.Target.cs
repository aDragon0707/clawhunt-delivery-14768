using UnrealBuildTool;
public class FrostCircuitStarterEditorTarget : TargetRules {
 public FrostCircuitStarterEditorTarget(TargetInfo Target) : base(Target) {
    Type=TargetType.Editor;
    DefaultBuildSettings=BuildSettingsVersion.V5;
    IncludeOrderVersion=EngineIncludeOrderVersion.Unreal5_6;
    ExtraModuleNames.Add("FrostCircuitStarter");
 }
}
