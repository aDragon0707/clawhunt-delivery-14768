#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameFramework/GameModeBase.h"
#include "Game.h"
#include "FrostCircuitStarter.generated.h"
UCLASS()
class FROSTCIRCUITSTARTER_API AFrostCircuitStarterHUD : public AHUD {
    GENERATED_BODY()
public:
    AFrostCircuitStarterHUD();
    virtual void Tick(float Seconds) override;
    virtual void DrawHUD() override;
private:
    Studio::Pad Control;
    Studio::Game Session;
    double Debt=0;
};
UCLASS()
class FROSTCIRCUITSTARTER_API AFrostCircuitStarterGameMode : public AGameModeBase {
    GENERATED_BODY()
public:
    AFrostCircuitStarterGameMode();
};
