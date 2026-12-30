#pragma once
#include "Stage.h"
namespace Studio {
inline RGB fade(RGB lo,RGB hi,int i,int n){
 unsigned f=unsigned(clip(float(i)*256/n,0,256)),t=256-f;
 return (((lo&0xff00ff)*t+(hi&0xff00ff)*f)>>8&0xff00ff)|(((lo&0x00ff00)*t+(hi&0x00ff00)*f)>>8&0x00ff00);
}
inline std::string two(int i){return (i<10?"0":"")+number(i);}
inline std::string tenths(int frames){return number(frames/60)+"."+number((frames%60)/6);}
inline void sky(Board& c,int y,int end,RGB top,RGB base,int res=3){
 for(int i=y;i<end;i+=res)c.rect(0,i,960,res+1,fade(top,base,i-y,end-y));
}
inline void cut(Board& c,float x,float y,float w,float h,RGB col,int r=5){
 c.rect(x+r,y,w-r,h-r,col);c.rect(x,y+r,w-r,h-r,col);
 for(int i=0;i<r;i++){c.rect(x+r-i,y+i,w-r+i,1.15f,col);c.rect(x,y+h-r+i,w-1-i,1.15f,col);}
}
inline void slash(Board& c,float x,float y,int count,RGB tint){
 for(int j=0;j<count;++j)c.line(x+j*7,y+9,x+j*7+4,y,3,tint);
}
inline void spark(Board& c,float x,float y,float age,RGB glow,int count=10){
 for(int j=0;j<count;j++){
    float a=j*2.4f,u=std::cos(a),v=std::sin(a),r=age*3+4,end=r+19+((j*13)%21);
    c.line(x+u*r,y+v*r,x+u*end,y+v*end,j%2?3:2,j%3?glow:White);
 }
 c.dot(x,y,12-age,White);
}
inline void meter(Board& c,float x,float y,float width,int value,int cap,RGB tint,int cells){
 float w=width*clip(float(value)/cap,0,1);
 c.rect(x,y,width,10,0x333751);
 if(w>0){c.rect(x,y,w,10,tint);c.rect(x,y,w,2,fade(tint,White,1,2));}
 for(int i=1;i<cells;i++)c.rect(x+i*width/cells,y,2,10,Ink);
}
inline void key(Board& c,int x,const std::string& hotkey,const std::string& desc,RGB tint,int y=503){
 int w=int(hotkey.size())*10+16;
 cut(c,x,y,w,25,0x30354F,4); c.text(x+8,y+3,14,tint,hotkey);c.text(x+w+9,y+3,14,White,desc);
}
inline void stroke(Board& c,float x,float y,float u,float v,int width,RGB col){
 c.line(x,y,u,v,width+5,0x100F23);c.line(x,y,u,v,width,col);
}
inline void outline(Board& c,float x,float y,int w,RGB col){
 cut(c,x-w-3,y-w-3,2*w+6,2*w+6,0x100F23,5);
 cut(c,x-w,y-w,2*w,2*w,col,4);
 c.rect(x-w+4,y-w,w*2-7,3,fade(col,White,1,2));
}
}
