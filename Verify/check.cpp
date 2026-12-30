#include "Game.h"
#include <iostream>
using namespace Studio;
int main(){
 int n=0,bad=0;auto check=[&](bool b,const char* s){++n;bad+=!b;std::cout<<(b?"PASS ":"FAIL ")<<s<<"\n";};
 Game a;a.sector=1;a.dist=230;a.lastValidDist=230;a.velocity=60;a.drift=2;Game b=a;
 Keys k{};k.space=true;b.step(k,{});a.step({},{});
 check(a.ice()&&a.drift>b.drift,"grip damps skid");
 a=Game();a.tick=4;a.step(k,{});check(a.energy==51,"grip drain");
 k={};k.j=true;a=Game();a.step(k,{});check(a.boost>0&&a.energy==26,"boost cost");
 a.tick=15;a.heat=98;a.step({},{});check(a.slow>0&&a.boost==0,"thermal trip");
 a=Game();a.velocity=80;a.heat=0;a.step({},{});check(a.velocity<=43,"cold speed cap");
 a=Game();a.side=-50;a.velocity=70;a.step({},{});check(a.wall==1&&a.penalty==46&&a.velocity<50,"wall");
 a.side=51;a.step({},{});check(a.wall==1,"wall cooldown");
 // Severe out-of-bounds line reset
 a=Game();a.side=62;a.velocity=70;a.step({},{});check(a.lineResets==1&&std::abs(a.side-a.grid(0))<0.01f&&a.drift==0.f,"severe OOB triggers line reset");
 // Wrong-way reverse detection
 a=Game();k={};k.down=true;a.step(k,{});check(a.wrongWay==1&&a.dist==0.f,"wrong-way standstill flagged");
 a=Game();a.dist=100;a.lastValidDist=150;a.velocity=0;a.step({},{});check(a.wrongWay==1&&a.dist==150.f,"reverse distance regression clamped");
 // Shortcut skipping sector rejected
 a=Game();a.dist=450;a.lastValidDist=450;a.velocity=70;a.step({},{});check(a.shortcutRejects==1&&a.sector==0&&a.dist<200.f,"shortcut skip rejected and reset");
 // Optional cell vs mandatory checkpoint distinction
 a=Game();a.dist=199.9f;a.lastValidDist=199.9f;a.velocity=70;a.side=-26;a.step({},{});check(a.tag==1&&a.perfect==1&&a.energy==66,"optional cell collected");
 a.dist=399.9f;a.lastValidDist=399.9f;a.step({},{});check(a.penalty==125&&a.tag==1&&a.sector==2,"optional cell missable with penalty");
 a=Game();a.sector=3;a.dist=799.9f;a.lastValidDist=799.9f;a.velocity=70;a.side=47.5f;a.step({},{});
 check(a.missedCheckpoints==1&&a.sector==3&&a.checkpointsOK==0&&a.dist<800.f,"mandatory checkpoint out-of-corridor resets before gate");
 a=Game();a.rival=200;a.dist=200;a.lastValidDist=200;a.tick=160;a.velocity=50;a.side=a.rivalLane();a.step({},{});check(a.ghostHit==65,"rival contact");
 a=Game();a.rival=4799.8f;a.step({},{});check(a.over&&!a.won,"rival first");
 a=Game();a.tick=5039;a.step({},{});check(a.over&&!a.won,"time");
 a=Game();a.sector=23;a.checkpointsOK=5;a.validLaps=2;a.tag=19;a.dist=4799.9f;a.lastValidDist=4799.9f;a.velocity=70;a.side=-18;a.step({},{});check(a.over&&!a.won,"20 cells fail");
 a=Game();a.sector=23;a.checkpointsOK=5;a.validLaps=2;a.tag=20;a.dist=4799.9f;a.lastValidDist=4799.9f;a.velocity=70;a.side=-18;a.step({},{});check(a.over&&a.won&&a.tag==21&&a.checkpointsOK==6&&a.validLaps==3,"21 cells + 6 checkpoints + 3 valid laps win");
 a=Game();Pad p;p.start=true;while(!a.over){p.next(a,a.demo());}
 std::cout<<"sector="<<a.sector<<" cp="<<a.checkpointsOK<<"/6 laps="<<a.validLaps<<"/3 cells="<<a.tag<<"/24 perfect="<<a.perfect<<" ticks="<<a.tick<<" penalty="<<a.penalty<<" best="<<a.record<<"\n";
 check(a.won&&a.sector==24&&a.checkpointsOK==6&&a.validLaps==3&&a.tag>=21,"full race win");
 k={};k.r=true;p.next(a,k);check(a.tick==0&&a.record==99999&&!a.over&&a.checkpointsOK==0&&a.validLaps==0,"new run");
 std::cout<<n<<" checks / "<<bad<<" failed\n";return bad;
}
