#pragma once
#include <cmath>
#include <string>
#include <algorithm>
namespace Studio {
using RGB=unsigned;
constexpr RGB White=0xFFF6DE, Ink=0x11172A, Red=0xF6584C, Mint=0x50E4C6, Gold=0xFFB441;
inline float clip(float v,float low,float high){return v<low?low:v>high?high:v;}
inline std::string number(int x){return std::to_string(x);}
struct Keys {
 bool left=false,right=false,up=false,down=false,j=false,k=false,space=false,enter=false,r=false,p=false;
};
struct Pad {
 Keys old{};
 bool pause=false;
 bool start=false;
 template<class G> void next(G& g,Keys b){
    if((b.r&&!old.r)||(!start&&b.enter&&!old.enter)||(g.over&&b.enter&&!old.enter)){
        g=G();start=true;pause=false;old=b;return;
    }
    if(start&&!g.over&&b.p&&!old.p)pause=!pause;
    if(start&&!g.over&&!pause)g.step(b,old);
    old=b;
 }
};
struct Board {
 virtual ~Board()=default;
 virtual void rect(float x,float y,float w,float h,RGB color)=0;
 virtual void line(float x,float y,float u,float v,float width,RGB color)=0;
 virtual void text(float x,float y,int size,RGB color,const std::string& str)=0;
 void dot(float x,float y,float r,RGB color){
    if(r<=0)return;
    int strips=r<6?6:22;
    for(int i=0;i<strips;++i){
        float t=(2*i+1.0f)/strips-1,half=r*std::sqrt(1-t*t);
        rect(x-half,y-r+i*2*r/strips,2*half,2*r/strips+.5f,color);
    }
 }
 void bar(float x,float y,float w,float progress,RGB color){
    rect(x,y,w,10,0x313A52);rect(x,y,w*clip(progress,0,1),10,color);
 }
 void banner(const std::string& title,const std::string& sub,RGB accent){
    rect(119,159,730,206,Ink);rect(119,159,8,206,accent);rect(127,159,722,2,0x68728A);
    text(155,185,15,accent,"S T U D I O    /    FULL RUN"); text(153,211,42,White,title);
    text(155,273,17,White,sub);text(155,316,16,accent,"ENTER   Start / Retry       P   Pause       R   Restart");
 }
};
inline void person(Board& c,float x,float floor,int face,float stride,float reach,bool guard,RGB coat,int flash,float lift=0){
    float y=floor-lift;RGB color=flash?White:coat;
    float lean=face*(guard?-6:reach*14);
    auto limb=[&](float a,float b,float u,float v,float w,RGB col){c.line(x+face*a,y+b,x+face*u,y+v,w+4,Ink);c.line(x+face*a,y+b,x+face*u,y+v,w,col);};
    for(int s:{-1,1}){
        float step=s*(22+stride*12);
        limb(0,-52,step*.66f+7,-30,16,0x3F506B);limb(step*.66f+7,-30,step,-6,14,s<0?0x354058:0x506383);limb(step-5,-5,step+12,-5,8,White);
    }
    c.line(x,y-47,x+lean,y-89,41,Ink);c.line(x,y-47,x+lean,y-89,33,color);
    c.rect(x-18,y-59,36,7,Gold);c.dot(x+lean,y-113,21,Ink);c.dot(x+lean,y-113,17,0xD89769);
    c.rect(x+lean-20,y-133,39,13,Ink);c.rect(x+lean-18,y-122,37,6,color);
    c.rect(x+lean+face*8-4,y-114,9,4,Ink);
    limb(-4,-88,-16,-68,14,coat);limb(-16,-68,12,guard?-116:-88,13,0xD89769);
    float end=guard?34:32+62*reach;float hi=guard?-112:-87;
    limb(6,-88,end*.56f,guard?-74:-69-16*reach,15,color);limb(end*.56f,guard?-74:-69-16*reach,end,hi,12,0xD89769);
    c.dot(x+face*end,y+hi,12,Ink);c.dot(x+face*end,y+hi,9,guard?Mint:color);
}
}