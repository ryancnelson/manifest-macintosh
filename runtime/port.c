#define WABT_BIG_ENDIAN 1
#define WASM_RT_USE_STACK_DEPTH_COUNT 0
#define WASM_RT_MEMCHECK_SIGNAL_HANDLER 0
#define NDEBUG
#include "native.c"
#include <Quickdraw.h>
#include <Windows.h>
#include <Menus.h>
#include <Events.h>
#include <Fonts.h>
#include <Dialogs.h>
#include <TextUtils.h>
#include <Memory.h>
#include <ToolUtils.h>
#include <stdlib.h>
typedef struct Z_env_instance_t { int placeholder; } Host;
static WindowPtr win;
static BitMap bits;
static GrafPort off;
static Ptr ram;
static Point pt;
static unsigned char key;
static Pattern grayPat={0xaa,0x55,0xaa,0x55,0xaa,0x55,0xaa,0x55};
void wasm_rt_trap(wasm_rt_trap_t t){exit(1);}
void wasm_rt_allocate_memory(wasm_rt_memory_t*m,u32 pages,u32 max){
 if(pages!=1||max!=1||!(ram=NewPtrClear(65536L)))exit(1);
 m->data=(u8*)ram;m->size=65536;m->pages=m->max_pages=1;
}
u32 wasm_rt_grow_memory(wasm_rt_memory_t*m,u32 n){return n?~0u:1;}
static void getbytes(void*out,u32 p,u32 n){
 if(p>65536||n>65536-p)exit(1);
 u8 *d=out;while(n--)*d++=ram[65535-p++];
}
static void str(Str255 s,u32 p,u32 n){if(n>255)n=255;s[0]=n;getbytes(s+1,p,n);}
u32 Z_envZ_desk_window(Host*h,u32 w,u32 t,u32 p,u32 n){
 Str255 title;str(title,p,n);
 Rect r;SetRect(&r,0,0,w,t);bits.bounds=r;bits.rowBytes=((w+15)/16)*2;
 bits.baseAddr=NewPtrClear((long)bits.rowBytes*t);
 if(!bits.baseAddr)return 0;
 OffsetRect(&r,(512-w)/2,(370-t)/2);
 win=NewWindow(NULL,&r,title,1,noGrowDocProc,(WindowPtr)-1L,1,0);
 if(!win)return 0;
 OpenPort(&off);SetPort(&off);SetPortBits(&bits);PortSize(w,t);ClipRect(&bits.bounds);
 TextFont(4);TextSize(9);return 1;
}
void Z_envZ_desk_show(Host*h){
 SetPort(win);CopyBits(&bits,&win->portBits,&bits.bounds,&bits.bounds,srcCopy,NULL);SetPort(&off);
}
void Z_envZ_desk_fill(Host*h,u32 x,u32 y,u32 w,u32 t,u32 ink){
 Rect r;SetRect(&r,x,y,x+w,y+t);
 if(!ink)EraseRect(&r);else if(ink==1)PaintRect(&r);else if(ink==2)FillRect(&r,&grayPat);else InvertRect(&r);
}
void Z_envZ_desk_frame(Host*h,u32 x,u32 y,u32 w,u32 t){Rect r;SetRect(&r,x,y,x+w,y+t);FrameRect(&r);}
static void draw(u32 x,u32 y,Str255 s,u32 ink){
 TextMode(ink?srcOr:srcBic);MoveTo(x,y+9);DrawString(s);
}
void Z_envZ_desk_text(Host*h,u32 x,u32 y,u32 p,u32 n,u32 ink){Str255 s;str(s,p,n);draw(x,y,s,ink);}
u32 Z_envZ_desk_width(Host*h,u32 p,u32 n){Str255 s;str(s,p,n);return StringWidth(s);}
void Z_envZ_desk_mono(Host*h,u32 x,u32 y,u32 p,u32 n,u32 inv){Z_envZ_desk_text(h,x,y,p,n,!inv);}
void Z_envZ_desk_num(Host*h,u32 x,u32 y,u32 v,u32 ink){
 Str255 s;int i=0;do{s[++i]='0'+v%10;v/=10;}while(v);s[0]=i;
 for(int j=1;j<=i/2;j++){u8 a=s[j];s[j]=s[i-j+1];s[i-j+1]=a;}draw(x,y,s,ink);
}
void Z_envZ_desk_pattern(Host*h,u32 x,u32 y,u32 w,u32 t,u32 p,u32 n){
 Pattern a;Rect r;getbytes(&a,p,8);SetRect(&r,x,y,x+w,y+t);FillRect(&r,&a);
}
void Z_envZ_desk_bitmap(Host*h,u32 x,u32 y,u32 w,u32 t,u32 p,u32 n){
 BitMap b;Rect r;SetRect(&b.bounds,0,0,w,t);b.rowBytes=((w+15)/16)*2;
 if(n!=b.rowBytes*t||n>32768)return;
 b.baseAddr=NewPtr(n);if(!b.baseAddr)return;
 getbytes(b.baseAddr,p,n);SetRect(&r,x,y,x+w,y+t);CopyBits(&b,&bits,&b.bounds,&r,srcCopy,NULL);DisposePtr(b.baseAddr);
}
void Z_envZ_desk_beep(Host*h){}
u32 Z_envZ_desk_x(Host*h){return pt.h;}
u32 Z_envZ_desk_y(Host*h){return pt.v;}
u32 Z_envZ_desk_key(Host*h){return key;}
u32 Z_envZ_desk_millis(Host*h){return TickCount()*50UL/3;}
u32 Z_envZ_nug_seed(Host*h){return TickCount();}

static int events(Host*h,long ms){
 Z_envZ_desk_show(h);
 unsigned long start=TickCount();
 for(;;){
  EventRecord e;WindowPtr w;Rect bounds={20,0,342,512};
  SetPort(win);
  int got=WaitNextEvent(everyEvent,&e,ms<0?3:0,NULL);
  SetPort(&off);
  if(got)switch(e.what){
   case updateEvt:SetPort(win);BeginUpdate(win);Z_envZ_desk_show(h);SetPort(win);EndUpdate(win);SetPort(&off);break;
   case mouseDown:
    switch(FindWindow(e.where,&w)){
     case inGoAway:if(TrackGoAway(w,e.where))return 6;break;
     case inDrag:DragWindow(w,e.where,&bounds);break;
     case inContent:SetPort(win);pt=e.where;GlobalToLocal(&pt);SetPort(&off);return 1;
    }break;
   case mouseUp:return 2;
   case keyDown:case autoKey:key=e.message&255;if((key=='q'&&(e.modifiers&cmdKey))||key==27)return 6;return 4;
  }
  if(Button()){Point p;SetPort(win);GetMouse(&p);SetPort(&off);if(p.h!=pt.h||p.v!=pt.v){pt=p;return 3;}}
  if(ms>=0&&(TickCount()-start)*1000UL>=(unsigned long)ms*60)return 7;
 }
}
u32 Z_envZ_desk_event(Host*h){return events(h,-1);}
u32 Z_envZ_desk_wait(Host*h,u32 ms){return events(h,ms);}
int main(void){
 InitGraf(&qd.thePort);InitFonts();InitWindows();InitMenus();TEInit();InitDialogs(NULL);InitCursor();
 Host host={0};Z_app_instance_t a={0};a.Z_env_instance=&host;
 init_globals(&a);init_memories(&a);Z_appZ_nug_run(&a);
 if(win){SetPort(win);ClosePort(&off);DisposeWindow(win);}return 0;
}

