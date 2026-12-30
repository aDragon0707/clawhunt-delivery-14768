#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameFramework/GameModeBase.h"
#include "Game.h"
#include "FrostCircuit.generated.h"
UCLASS()
class FROSTCIRCUIT_API AFrostCircuitHUD : public AHUD {
    GENERATED_BODY()
public:
    AFrostCircuitHUD();
    virtual void Tick(float Seconds) override;
    virtual void DrawHUD() override;
private:
    Studio::Pad Control;
    Studio::Game Session;
    double Debt=0;
};
UCLASS()
class FROSTCIRCUIT_API AFrostCircuitGameMode : public AGameModeBase {
    GENERATED_BODY()
public:
    AFrostCircuitGameMode();
};
