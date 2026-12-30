#define _WIN32_WINNT 0x0601
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include "Game.h"
using namespace Studio;
static COLORREF rgb32(RGB c){return RGB((c>>16)&255,(c>>8)&255,c&255);}
struct ScreenBoard:Board{
 HDC dc;HBITMAP image;HGDIOBJ original;void* pixels=nullptr;
 ScreenBoard(){
    dc=CreateCompatibleDC(nullptr);BITMAPINFO b{};b.bmiHeader.biSize=40;b.bmiHeader.biWidth=960;b.bmiHeader.biHeight=540;b.bmiHeader.biPlanes=1;b.bmiHeader.biBitCount=32;
    image=CreateDIBSection(dc,&b,DIB_RGB_COLORS,&pixels,0,0);original=SelectObject(dc,image);SetBkMode(dc,TRANSPARENT);
 }
 ~ScreenBoard(){SelectObject(dc,original);DeleteObject(image);DeleteDC(dc);}
 void rect(float x,float y,float w,float h,RGB c)override{
    RECT area{LONG(std::floor(x)),LONG(std::floor(y)),LONG(std::ceil(x+w)),LONG(std::ceil(y+h))};
    SetDCBrushColor(dc,rgb32(c));FillRect(dc,&area,(HBRUSH)GetStockObject(DC_BRUSH));
 }
 void line(float x,float y,float u,float v,float w,RGB c)override{
    auto pen=CreatePen(PS_SOLID,int(w),rgb32(c));auto o=SelectObject(dc,pen);
    MoveToEx(dc,int(x),int(y),nullptr);LineTo(dc,int(u),int(v));SelectObject(dc,o);DeleteObject(pen);
 }
 void text(float x,float y,int size,RGB c,const std::string& s)override{
    auto f=CreateFontA(-size,0,0,0,FW_BOLD,0,0,0,ANSI_CHARSET,0,0,ANTIALIASED_QUALITY,0,"Segoe UI");
    auto o=SelectObject(dc,f);SetTextColor(dc,rgb32(c));TextOutA(dc,int(x),int(y),s.c_str(),int(s.size()));SelectObject(dc,o);DeleteObject(f);
 }
 bool dump(const char* path){
    GdiFlush();FILE* f=std::fopen(path,"wb");if(!f)return false;
    BITMAPFILEHEADER b{};b.bfType=0x4d42;b.bfOffBits=54;b.bfSize=54+960*540*4;
    BITMAPINFOHEADER a{};a.biSize=40;a.biWidth=960;a.biHeight=540;a.biPlanes=1;a.biBitCount=32;
    fwrite(&b,1,sizeof(b),f);fwrite(&a,1,40,f);bool ok=fwrite(pixels,4,960*540,f)==960*540;fclose(f);return ok;
 }
};
static ScreenBoard* board=nullptr;static Game game;static Pad pad;
static bool held(int key){return (GetAsyncKeyState(key)&0x8000)!=0;}
static LRESULT CALLBACK handle(HWND win,UINT msg,WPARAM p,LPARAM l){
 if(msg==WM_DESTROY){PostQuitMessage(0);return 0;}
 if(msg==WM_KILLFOCUS&&pad.start&&!game.over)pad.pause=true;
 if(msg==WM_TIMER){
    if(GetForegroundWindow()==win){
      static ULONGLONG last=GetTickCount64();static int debt=0;
      auto now=GetTickCount64();debt+=int((now-last)>100?100:now-last)*60;last=now;
      Keys b{held('A')||held(VK_LEFT),held('D')||held(VK_RIGHT),held('W')||held(VK_UP),held('S')||held(VK_DOWN),held('J'),held('K'),held(VK_SPACE),held(VK_RETURN),held('R'),held('P')};
      while(debt>=1000){pad.next(game,b);debt-=1000;}
      InvalidateRect(win,nullptr,FALSE);
    }return 0;
 }
 if(msg==WM_PAINT){PAINTSTRUCT ps;auto dc=BeginPaint(win,&ps);RECT rc;GetClientRect(win,&rc);game.draw(*board,pad);StretchBlt(dc,0,0,rc.right,rc.bottom,board->dc,0,0,960,540,SRCCOPY);EndPaint(win,&ps);return 0;}
 return DefWindowProc(win,msg,p,l);
}
int main(int argc,char** argv){
 ScreenBoard surface;board=&surface;
 if(argc==2&&std::string(argv[1])=="--proof"){
    game.draw(surface,pad);if(!surface.dump("intro.bmp"))return 1;
    Keys start{};start.enter=true;pad.next(game,start);
    for(int i=0;i<Game::ProofFrame;++i)pad.next(game,game.demo());
    if(game.over||!pad.start)return 3;
    game.draw(surface,pad);return surface.dump("run.bmp")?0:2;
 }
 if(argc==2&&std::string(argv[1])=="--scenes"){
    Keys start{};start.enter=true;pad.next(game,start);
    auto snapshot=[&](const char* id){game.draw(surface,pad);if(!surface.dump(id))std::exit(8);};
    bool first=false,second=false;
    for(int i=0;i<13000&&!game.over;i++){
       pad.next(game,game.demo());
       if(!game.over){
          if(i==30){pad.pause=true;snapshot("pause.bmp");pad.pause=false;}
          if(!first&&game.boost>0&&game.sector>1){snapshot("action.bmp");first=true;}
          if(!second&&game.sector>=17&&game.assist&&game.goal()-game.dist<117){snapshot("special.bmp");second=true;}
       }
    }
    if(!game.over||!game.won)return 6;
    snapshot("finish.bmp");
    Game idle;Pad wait;wait.start=true;
    for(int i=0;i<12000&&!idle.over;i++)wait.next(idle,Keys{});
    if(!idle.over||idle.won)return 7;
    game=idle;pad=wait;snapshot("loss.bmp");
    return first&&second?0:9;
 }
 HINSTANCE h=GetModuleHandle(nullptr);WNDCLASSA wc{};wc.hInstance=h;wc.lpfnWndProc=handle;wc.lpszClassName="StudioPreview";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassA(&wc);
 RECT rc{0,0,960,540};AdjustWindowRect(&rc,WS_OVERLAPPEDWINDOW,FALSE);
 HWND w=CreateWindowA(wc.lpszClassName,"GDI preview / FrostCircuit / not Unreal",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,rc.right-rc.left,rc.bottom-rc.top,nullptr,nullptr,h,nullptr);
 if(!w)return 1;
 SetTimer(w,1,12,nullptr);ShowWindow(w,SW_SHOW);
 MSG m;while(GetMessage(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}return 0;
}
