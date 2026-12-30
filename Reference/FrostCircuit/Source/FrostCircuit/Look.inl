 // Fit the complete racing envelope between the instruments.
 static float screenY(float m,float lateral){return 261.f+.845f*(cy(m,lateral)-275.f);}
 static void racer(Board& c,float m,float lanePos,bool player,bool trail,bool slideFX){
    float x=cx(m,lanePos),y=screenY(m,lanePos);
    float u=cx(m+4,lanePos)-cx(m-4,lanePos),v=screenY(m+4,lanePos)-screenY(m-4,lanePos);
    float length=std::sqrt(u*u+v*v);u/=length;v/=length;
    RGB coat=player?0xFF353C:0x9443F8,bright=player?0xFFA857:0xD4A0FF;
    auto strokeAt=[&](float a,float b,float d,float e,float width,RGB tint){
        c.line(x+a*u-b*v,y+a*v+b*u,x+d*u-e*v,y+d*v+e*u,width,tint);
    };
    if(trail){
       for(int f:{-1,1}){
          strokeAt(-13,f*8,-46,f*13,5,Mint);strokeAt(-17,f*8,-33,f*10,2,White);
       }
    }
    if(slideFX){for(int j=0;j<4;j++)strokeAt(-18,6-j*3,-42,16-j*4,2,Gold);}
    for(int f:{-1,1}){
       strokeAt(-16,f*11,13,f*11,8,0x0A152B);
       strokeAt(-12,f*11,12,f*11,3,bright);
    }
    strokeAt(-14,0,15,0,22,Ink);strokeAt(-14,0,15,0,17,coat);
    strokeAt(10,-6,10,6,4,bright);strokeAt(-5,0,4,0,11,Ink);
    strokeAt(3,-4,3,3,3,0x96F1FA);strokeAt(-19,-12,-19,12,6,Ink);strokeAt(-19,-10,-19,10,3,coat);
    for(int f:{-1,1}){strokeAt(16,4*f,17,7*f,4,White);strokeAt(-15,4*f,-15,7*f,3,Gold);}
    if(player){
       strokeAt(31,0,36,0,6,Ink);strokeAt(28,-5,35,0,3,Red);strokeAt(28,5,35,0,3,Red);
    }
 }
 static void greenhouse(Board& c,int x,int y,int radius){
    c.dot(x,y,radius+4,0x0D2838);c.dot(x,y,radius,0x367A77);
    c.dot(x-3,y-2,radius-6,0x28645C);
    for(int i=0;i<13;i++){
       float a=i*2.4f,r=radius*(i%2?.51f:.73f);
       c.dot(x+std::cos(a)*r,y+std::sin(a)*r,radius/6,i%3?0x52B97F:0xAFD469);
    }
    for(int k=0;k<8;k++)c.line(x,y,x+std::cos(k*Tau/8)*radius,y+std::sin(k*Tau/8)*radius,2,0x8AC9B2);
    c.dot(x,y,7,Ink);c.dot(x,y,4,Gold);
    for(int i=0;i<6;i++){
       float a=3.44f+i*.20f;c.line(x+std::cos(a)*(radius-3),y+std::sin(a)*(radius-3),x+std::cos(a+.20f)*(radius-3),y+std::sin(a+.20f)*(radius-3),3,0xE4FFDA);
    }
 }
 void draw(Board& c,const Pad& p)const{
    const bool live=p.start&&!p.pause&&!over;
    c.rect(0,0,960,540,0x10283C);sky(c,48,466,0x205466,0x10394A,6);
    for(int j=0;j<31;j++)c.line(j*38,48,j*38-185,462,1,0x286175);
    for(int j=0;j<12;j++)c.rect(0,54+j*38,960,1,0x286175);
    for(int s:{-1,1}){
       int mid=480+s*402;
       for(int j=0;j<10;j++){
          float t=mid+24*(j-5);int depth=14+(j*41)%46;
          c.line(t,55,t,55+depth,26,0x307084);c.line(t,466,t,466-depth,26,0x2E6177);
       }
       for(int k:{0,1}){
          int y=k?412:113;
          for(int j=0;j<5;j++){int x=mid+j*19-36;int top=y+j*19%21;c.line(x,top,x,top+22,4,0x122C3D);
             for(int z=0;z<3;z++){c.line(x,top+z*6,x-6-z*2,top+z*6+7,4,0x6BB7B5);c.line(x,top+z*6,x+6+z*2,top+z*6+7,4,0x358498);}}
       }
    }
    for(int j=0;j<110;j++)c.rect((j*317+tick/7)%959,54+(j*173+tick/4)%390,1+j%3,2,0xA5E2E5);
    for(int f:{-1,1}){
       c.line(480,261+f*24,480+f*193,261+f*24,9,Ink);
       c.line(480,261+f*24,480+f*193,261+f*24,3,0x6EC6B3);
    }
    greenhouse(c,330,261,41);greenhouse(c,608,258,42);greenhouse(c,469,263,65);
    for(int j=0;j<3;j++)for(int i=0;i<144;i++){
       float m=1600.f*i/144.f,next=1600.f*(i+1)/144.f;
       int k=i/18;bool slick=k%4==1||k%4==2;
       RGB color=j==0?0x08172B:j==1?0x5D92AB:slick?0x8DD7E5:0x467F99;
       float angle=Tau*i/144.f,scale=1.f-.15f*std::abs(std::sin(angle));
       c.line(cx(m,0),screenY(m,0),cx(next,0),screenY(next,0),(j==0?117:j==1?110:103)*scale,color);
    }
    for(int i=0;i<128;i++){
       float m=12.5f*i;
       bool slick=i/16%4==1||i/16%4==2;
       for(int s:{-1,1}){
          c.line(cx(m,52*s),screenY(m,52*s),cx(m+12.5f,52*s),screenY(m+12.5f,52*s),5,i%2?0xEAFDF4:0x172C51);
          c.line(cx(m,41*s),screenY(m,41*s),cx(m+12.5f,41*s),screenY(m+12.5f,41*s),2,slick?0xDCF5ED:0x7BAEC1);
       }
       if(i%2==0)c.line(cx(m,0),screenY(m,0),cx(m+13,0),screenY(m+13,0),2,0xE8FFF4);
       if(slick&&i%3==0){
          float r=(i*13)%46-23;
          c.line(cx(m,r-9),screenY(m,r-9),cx(m+4,r+7),screenY(m+4,r+7),2,0xB3EAE6);
          c.line(cx(m+4,r+7),screenY(m+4,r+7),cx(m+11,r+13),screenY(m+11,r+13),2,0xB3EAE6);
       }
    }
    for(int i=0;i<8;++i){
       float m=(i+1)*200.f,r=grid(i),x=cx(m,r),y=screenY(m,r);
       bool target=i==sector%8&&!over;
       RGB tint=target?Gold:0x2AA18B;
       c.line(cx(m,r-16),screenY(m,r-16),cx(m,r+16),screenY(m,r+16),9,Ink);
       c.line(cx(m,r-16),screenY(m,r-16),cx(m,r+16),screenY(m,r+16),5,tint);
       if(target)c.dot(x,y,16+std::sin(tick*.12f)*2,White);
       c.dot(x,y,13,Ink);c.dot(x,y,10,tint);
       c.text(x-4,y-9,14,target?Ink:White,number(i+1));
    }
    racer(c,rival,rivalLane(),false,false,false);
    racer(c,dist,side,true,live&&boost,live&&(slide||ghostHit));
    c.rect(0,0,960,55,0x091B30);
    c.text(18,7,13,Mint,"FROST CIRCUIT");c.text(18,25,17,White,"LAP  0"+number(sector>=16?3:1+sector/8)+" / 03");
    c.text(190,7,13,0xA8CECC,"CELLS >=21 / CP 6");c.text(190,24,19,Mint,two(tag)+" / 24");
    c.text(368,7,13,0xA8CECC,"TIME LEFT");c.text(368,24,19,White,tenths(tick+penalty>5040?0:5040-tick-penalty)+" s");
    c.text(498,7,13,0xA8CECC,"PENALTY");c.text(498,24,19,Gold,"+"+tenths(penalty));
    c.text(642,7,13,0xA8CECC,"RACE GAP");c.text(642,24,18,dist>=rival?Mint:Gold,(dist>=rival?"LEAD  ":"CHASE  ")+number(int(std::abs(rival-dist)))+" m");
    c.text(824,7,13,0xA8CECC,"SPEED");c.text(824,24,18,White,number(int(velocity*3.6f))+" km/h");
    c.rect(0,463,960,77,0x0A1A2C);
    if(live){
       // No live dashboard over the racing surface. The side gauge matches +/-16 hit tolerance.
       c.text(18,472,14,ice()?Mint:Gold,(ice()?"ICE":"GRIP")+std::string("    /    CELL ")+two(sector%8+1));
       c.text(18,496,17,White,number(int(goal()-dist))+" m   "+(grid(sector)>9?"OUTER":grid(sector)<-9?"INNER":"CENTER"));
       c.text(213,472,13,White,"IN");c.text(409,472,13,White,"OUT");
       c.rect(224,503,199,5,0x7095A6);c.rect(323+grid(sector)*2-32,498,64,15,Mint);c.dot(323+side*2,505,8,Red);
       c.text(273,472,13,Mint,assist?"ASSIST ON":"ALIGN");
       c.text(475,472,14,White,"HEAT   "+number(heat));meter(c,475,500,112,heat,100,heat>=90?Red:Gold,5);
       c.text(613,472,14,White,"ENERGY   "+number(energy));meter(c,613,500,112,energy,100,Mint,5);
       c.text(758,472,14,Gold,slow?"THERMAL LIMIT":slide?"WALL HIT":ghostHit?"CONTACT":boost?"BOOST ACTIVE":heat<=5?"COLD LIMIT":"J   BOOST    /   26");
       c.text(758,497,13,White,"SPACE    GRIP      P    PAUSE");
    }else{
       cut(c,310,218,337,87,Ink,10);c.rect(324,218,66,4,Mint);
       c.text(330,229,24,White,!p.start?"FROST CIRCUIT":p.pause?"PAUSED":won?"HARVEST SECURE":"RUN FAILED");
       c.text(330,267,14,Mint,!p.start?"ENTER   21 cells / 3 laps / beat rival":p.pause?"P    Resume    /    R    Restart":"ENTER   Retry    /    Perfect  "+number(perfect));
       c.text(22,469,14,Gold,"RED CAR    /    Beat the purple car in under 84 seconds. Use grip on ice. Avoid overheating.");
       key(c,21,"W S","SPEED",Mint,498);key(c,192,"A D","IN / OUT",Mint,498);
       key(c,395,"SPACE","GRIP",Mint,498);key(c,600,"J","BOOST",Mint,498);key(c,805,"P","PAUSE",Mint,498);
    }
 }
