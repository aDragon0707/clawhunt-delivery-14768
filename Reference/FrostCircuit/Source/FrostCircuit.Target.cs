using UnrealBuildTool;
public class FrostCircuitTarget : TargetRules {
 public FrostCircuitTarget(TargetInfo Target) : base(Target) {
    Type=TargetType.Game;
    DefaultBuildSettings=BuildSettingsVersion.V5;
    IncludeOrderVersion=EngineIncludeOrderVersion.Unreal5_6;
    ExtraModuleNames.Add("FrostCircuit");
 }
}
