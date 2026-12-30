#include "FrostCircuitStarter.h"
#include "Modules/ModuleManager.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, FrostCircuitStarter, "FrostCircuitStarter");
AFrostCircuitStarterGameMode::AFrostCircuitStarterGameMode(){
    HUDClass=AFrostCircuitStarterHUD::StaticClass();
    DefaultPawnClass=nullptr;
}
AFrostCircuitStarterHUD::AFrostCircuitStarterHUD(){
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.bStartWithTickEnabled=true;
}
void AFrostCircuitStarterHUD::Tick(float Seconds){
    Super::Tick(Seconds);
    APlayerController* PC=GetOwningPlayerController();if(!PC)return;
    auto D=[PC](const FKey& Key){return PC->IsInputKeyDown(Key);};
    Studio::Keys B{D(EKeys::A)||D(EKeys::Left),D(EKeys::D)||D(EKeys::Right),
                   D(EKeys::W)||D(EKeys::Up),D(EKeys::S)||D(EKeys::Down),
                   D(EKeys::J),D(EKeys::K),D(EKeys::SpaceBar),D(EKeys::Enter),D(EKeys::R),D(EKeys::P)};
    Debt+=FMath::Min(Seconds,.12f)*60.0;
    while(Debt>=1.0){Control.next(Session,B);Debt-=1.0;}
}
namespace {
struct FStudioBoard final : Studio::Board {
    AHUD& H;float S,X,Y;
    FStudioBoard(AHUD& In,float W,float Height):H(In),S(FMath::Min(W/960.f,Height/540.f)),X((W-960*S)*.5f),Y((Height-540*S)*.5f){}
    static FLinearColor C(unsigned V){return FLinearColor::FromSRGBColor(FColor((V>>16)&255,(V>>8)&255,V&255,255));}
    void rect(float A,float B,float W,float Height,unsigned V)override{
        if(W>0 && Height>0) H.DrawRect(C(V),X+S*A,Y+S*B,W*S,Height*S);
    }
    void line(float A,float B,float U,float Z,float T,unsigned V)override{
        H.DrawLine(X+S*A,Y+S*B,X+S*U,Y+S*Z,C(V),T*S);
    }
    void text(float A,float B,int Size,unsigned V,const std::string& Str)override{
        FString Label(UTF8_TO_TCHAR(Str.c_str())); UFont* Font=GEngine->GetMediumFont();
        float TW=0,TH=0;H.GetTextSize(Label,TW,TH,Font);
        H.DrawText(Label,C(V),X+A*S,Y+B*S,Font,S*Size/FMath::Max(TH,1.f),false);
    }
};
}
void AFrostCircuitStarterHUD::DrawHUD(){
    Super::DrawHUD();if(!Canvas||!GEngine)return;
    FStudioBoard Frame(*this,Canvas->SizeX,Canvas->SizeY);Session.draw(Frame,Control);
}
