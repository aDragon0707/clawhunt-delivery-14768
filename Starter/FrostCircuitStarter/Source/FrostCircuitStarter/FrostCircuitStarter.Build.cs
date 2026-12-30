using UnrealBuildTool;
public class FrostCircuitStarter : ModuleRules {
 public FrostCircuitStarter(ReadOnlyTargetRules Target) : base(Target) {
    PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;
    PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","InputCore"});
 }
}
