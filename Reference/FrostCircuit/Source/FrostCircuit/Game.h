#pragma once
#include "Stage.h"
#include "Visual.h"
namespace Studio {
struct Game{
 static constexpr int ProofFrame=377;
 int tick=0,sector=0,heat=72,energy=52,tag=0,wall=0,slow=0,slide=0,perfect=0,boost=0,penalty=0,split=0,record=99999,ghostHit=0;
 // Distinguish mandatory checkpoints (every 4th sector: 3,7,11,15,19,23 => 6 total) vs missable energy cells (24 total, min 21)
 int checkpointsOK=0,missedCheckpoints=0,wrongWay=0,shortcutRejects=0,lineResets=0,validLaps=0;
 float dist=0,side=0,drift=0,velocity=0,rival=0,lastValidDist=0;bool over=false,won=false,assist=false;
 static constexpr float Tau=6.2831853f;
 static float grid(int k){float v[]={-26,23,0,-25,28,-4,25,-18};return v[k%8];}
 static bool isMandatoryCheckpoint(int s){return (s%4)==3;}
 static float cx(float m,float r){float a=m*Tau/1600;return 474+(317+r)*std::cos(a)+29*std::sin(2*a);}
 static float cy(float m,float r){float a=m*Tau/1600;return 275+(151+r)*std::sin(a)-11*std::cos(3*a);}
 bool ice()const{return sector%4==1||sector%4==2;}
 float goal()const{return (sector+1)*200.f;}
 float rivalLane()const{return 26*std::sin(rival*.012f);}
 void resetBeforeSector(){
    dist=sector*200.f+20.f;
    lastValidDist=dist;
    side=grid(sector);
    drift=0;
    velocity*=.40f;
 }
 void step(Keys b,Keys old){
    if(over)return;
    ++tick;if(slow)--slow;
    if(slide)--slide;
    if(ghostHit)--ghostHit;
    assist=b.space&&energy>0;
    if(assist&&tick%5==0)--energy;
    if(b.j&&!old.j&&energy>=26&&!boost&&heat<90){boost=85;energy-=26;}
    if(tick%16==0)heat=int(clip(heat+(boost?6:ice()?-3:-1),0,100));
    if(heat>=99){slow=97;boost=0;heat=64;}
    if(boost)--boost;
    if(b.down&&!b.up&&velocity<=0.01f){++wrongWay;}
    float limit=slow?27:boost?105:heat<=5?43:80;
    velocity=clip(velocity+(b.up?.32f:-.25f)-(b.down?.88f:0)+(boost?.65f:0),0,limit);
    float slip=(ice()&&!assist)?.959f:.82f;
    float curve=std::cos(dist*.01178f)*.045f*(velocity/80);
    drift=drift*slip+(b.right-b.left)*(assist?.33f:ice()?.176f:.26f)+curve;
    side+=drift*clip(velocity/50,0,1);
    if(std::abs(side)>58.f){
       // Severe out-of-bounds line reset
       ++lineResets;
       side=grid(sector);drift=0;velocity*=.40f;
       if(!slide){slide=35;penalty+=46;++wall;}
    }else if(std::abs(side)>49){
       side=clip(side,-48,48);drift*=-.58f;
       if(!slide){slide=35;velocity*=.60f;penalty+=46;++wall;}
    }
    rival+=(61.2f+7.1f*std::sin(tick*.008f))/60;
    dist+=velocity/60;
    if(dist<lastValidDist){++wrongWay;dist=lastValidDist;velocity=0;}
    else{lastValidDist=dist;}
    if(tick>145&&std::abs(rival-dist)<16&&std::abs(side-rivalLane())<11&&!ghostHit){
       drift=side<rivalLane()?-2.9f:2.9f;velocity*=.84f;ghostHit=65;
    }
    if(dist>=(sector+2)*200.f){
       // Shortcut skipping a sector/checkpoint is rejected and reset
       ++shortcutRejects;penalty+=125;resetBeforeSector();
    }else if(dist>=goal()){
       bool hitCell=std::abs(side-grid(sector))<=16;
       if(isMandatoryCheckpoint(sector)){
          // Mandatory checkpoint requires staying on-course within gate corridor (<=46); cell collection inside +/-16 still tracked separately
          if(std::abs(side)>46.f){
             ++missedCheckpoints;penalty+=125;resetBeforeSector();
          }else{
             ++checkpointsOK;
             if(hitCell){++tag;energy=int(clip(energy+14,0,100));heat=int(clip(heat+9,0,100));if(std::abs(side-grid(sector))<6)++perfect;}
             else{penalty+=125;heat=int(clip(heat-17,0,100));}
             ++sector;
             if(sector%8==0){
                int lap=tick+penalty-split;record=record<lap?record:lap;split=tick+penalty;
                if(checkpointsOK==sector/4)++validLaps;
             }
          }
       }else{
          // Regular optional/missable energy cell sector
          if(hitCell){
             ++tag;energy=int(clip(energy+14,0,100));heat=int(clip(heat+9,0,100));
             if(std::abs(side-grid(sector))<6)++perfect;
          }else{penalty+=125;heat=int(clip(heat-17,0,100));}
          ++sector;
       }
    }
    over=sector>=24||tick+penalty>=5040||rival>=4800;
    won=sector==24&&checkpointsOK==6&&validLaps==3&&tag>=21&&tick+penalty<5040&&rival<4800;
 }
 Keys demo()const{
    Keys b;b.up=true;b.space=ice()&&energy>33;
    float delta=grid(sector)-side-(b.space||!ice()?5.2f:18.f)*drift;
    b.left=delta<-.8f;b.right=delta>.8f;
    b.j=!boost&&energy>=26&&heat<48&&velocity>=39;
    return b;
 }
 #include "Look.inl"
};
}
