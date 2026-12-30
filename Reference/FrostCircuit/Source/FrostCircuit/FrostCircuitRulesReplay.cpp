#include "FrostCircuit.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFrostCircuitRulesReplay, "Arcade.FrostCircuit.RulesReplay",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FFrostCircuitRulesReplay::RunTest(const FString& Parameters)
{
    using Studio::Game;
    using Studio::Keys;
    using Studio::Pad;
    int32 SeenCases = 0;
    bool bAllPassed = true;
    const auto VerifyStep = [&](bool bResult, const char* Label)
    {
        ++SeenCases;
        bAllPassed &= TestTrue(UTF8_TO_TCHAR(Label), bResult);
    };
    Game a;a.sector=1;a.dist=230;a.lastValidDist=230;a.velocity=60;a.drift=2;Game b=a;
    Keys k{};k.space=true;b.step(k,{});a.step({},{});
    VerifyStep(a.ice()&&a.drift>b.drift,"grip damps skid");
    a=Game();a.tick=4;a.step(k,{});VerifyStep(a.energy==51,"grip drain");
    k={};k.j=true;a=Game();a.step(k,{});VerifyStep(a.boost>0&&a.energy==26,"boost cost");
    a.tick=15;a.heat=98;a.step({},{});VerifyStep(a.slow>0&&a.boost==0,"thermal trip");
    a=Game();a.velocity=80;a.heat=0;a.step({},{});VerifyStep(a.velocity<=43,"cold speed cap");
    a=Game();a.side=-50;a.velocity=70;a.step({},{});VerifyStep(a.wall==1&&a.penalty==46&&a.velocity<50,"wall");
    a.side=51;a.step({},{});VerifyStep(a.wall==1,"wall cooldown");
    a=Game();a.side=62;a.velocity=70;a.step({},{});VerifyStep(a.lineResets==1&&std::abs(a.side-a.grid(0))<0.01f,"line reset on severe OOB");
    a=Game();k={};k.down=true;a.step(k,{});VerifyStep(a.wrongWay==1&&a.dist==0.f,"wrong-way standstill");
    a=Game();a.dist=100;a.lastValidDist=150;a.velocity=0;a.step({},{});VerifyStep(a.wrongWay==1&&a.dist==150.f,"reverse distance clamped");
    a=Game();a.dist=450;a.lastValidDist=450;a.velocity=70;a.step({},{});VerifyStep(a.shortcutRejects==1&&a.sector==0&&a.dist<200.f,"shortcut rejected");
    a=Game();a.dist=199.9f;a.lastValidDist=199.9f;a.velocity=70;a.side=-26;a.step({},{});VerifyStep(a.tag==1&&a.perfect==1&&a.energy==66,"optional cell");
    a.dist=399.9f;a.lastValidDist=399.9f;a.step({},{});VerifyStep(a.penalty==125&&a.tag==1&&a.sector==2,"optional cell missable");
    a=Game();a.sector=3;a.dist=799.9f;a.lastValidDist=799.9f;a.velocity=70;a.side=47.5f;a.step({},{});VerifyStep(a.missedCheckpoints==1&&a.sector==3&&a.checkpointsOK==0,"mandatory checkpoint resets");
    a=Game();a.rival=200;a.dist=200;a.lastValidDist=200;a.tick=160;a.velocity=50;a.side=a.rivalLane();a.step({},{});VerifyStep(a.ghostHit==65,"rival contact");
    a=Game();a.rival=4799.8f;a.step({},{});VerifyStep(a.over&&!a.won,"rival first");
    a=Game();a.tick=5039;a.step({},{});VerifyStep(a.over&&!a.won,"time");
    a=Game();a.sector=23;a.checkpointsOK=5;a.validLaps=2;a.tag=19;a.dist=4799.9f;a.lastValidDist=4799.9f;a.velocity=70;a.side=-18;a.step({},{});VerifyStep(a.over&&!a.won,"20 cells fail");
    a=Game();a.sector=23;a.checkpointsOK=5;a.validLaps=2;a.tag=20;a.dist=4799.9f;a.lastValidDist=4799.9f;a.velocity=70;a.side=-18;a.step({},{});VerifyStep(a.over&&a.won&&a.tag==21&&a.checkpointsOK==6&&a.validLaps==3,"21 cells + 6 cp win");
    a=Game();Pad p;p.start=true;int ReplayBudget = 12000;
    while(!a.over && ReplayBudget-- > 0) { p.next(a,a.demo()); }
    if(!a.over) { AddError(TEXT("Replay exceeded 12000 simulation ticks")); return false; }
    VerifyStep(a.won&&a.sector==24&&a.checkpointsOK==6&&a.validLaps==3&&a.tag>=21,"full race win");
    k={};k.r=true;p.next(a,k);VerifyStep(a.tick==0&&a.record==99999&&!a.over&&a.checkpointsOK==0,"new run");
    const bool bComplete = TestEqual(TEXT("Independent rule case count"), SeenCases, 21);
    return bAllPassed && bComplete;
}
#endif
