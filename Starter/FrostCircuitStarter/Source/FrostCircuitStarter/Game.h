#pragma once
#include "Stage.h"
namespace Studio {
struct Game {
    bool over=false; int ticks=0; float cursor=480;
    void step(Keys b,Keys) {
        ++ticks;cursor=clip(cursor+(b.right-b.left)*4,25,935);
        // TODO: implement the mechanics and stage data in the design brief.
    }
    void draw(Board& c,const Pad& pad)const {
        c.rect(0,0,960,540,Ink);
        c.text(45,50,31,Mint,"FrostCircuitStarter    /    WORKSPACE");
        c.text(45,119,19,White,"ENTER  begin    A/D  move    P  pause    R  reset");
        c.text(45,169,16,Gold,"Build an ice circuit with temperature, grip assist, pickups, a rival and lap splits.");
        c.rect(35,370,890,6,White);c.dot(cursor,342,22,Gold);
        c.text(45,450,20,White,pad.pause?"PAUSE":"TICKS   "+number(ticks));
    }
};
}