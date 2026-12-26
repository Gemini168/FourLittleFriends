#include "render.h"
#include "winapi.h"
#include "../build/music.h"
extern byte danceA[],danceB[],danceC[],danceD[];
static int soundOn=0,playingNo=-1,pausedNo=-1;
static byte resumeAudio[AUDIO_BUFFER];
static int frozen(void){return scene>=17&&performanceNo==pausedNo;}
static void littleEndian(byte *p,ui n){
 for(int k=0;k<4;k++)p[k]=(byte)(n>>(k*8));
}
static void stopTrack(void){
 if(playingNo!=-1){PlaySoundW(0,0,0);playingNo=-1;}
}
static void soundForFrame(void){
 // The final two seconds of the peek routine are a silent walk home.
 // Check the end before the performance-number shortcut, including seeks.
 if(!HAVE_TRACKS||!soundOn||scene<17||scene>20||frozen()||
    (scene==19&&t>=12.5)||t*192000>=wavData[scene-17]){stopTrack();return;}
 if(playingNo==performanceNo)return;
 stopTrack();
 // Static aligned PCM resources stay valid for the entire async playback.
 str wav=(str)(scene==17?danceA:scene==18?danceB:scene==19?danceC:danceD);
 // A paused dance can be stepped at 120 Hz. On resume start a valid
 // in-memory PCM stream at the corresponding stereo sample.
 if(HAVE_TRACKS&&t>=1./48000){
  ui hdr=wavHeaders[scene-17],bytes=wavData[scene-17],skip=(ui)(t*48000)*4;
  if(skip>=bytes){playingNo=performanceNo;return;}
  const byte *src=(const byte*)wav;
  for(ui k=0;k<hdr;k++)resumeAudio[k]=src[k];
  for(ui k=0;k<bytes-skip;k++)resumeAudio[hdr+k]=src[hdr+skip+k];
  littleEndian(resumeAudio+4,hdr+bytes-skip-8);
  littleEndian(resumeAudio+hdr-4,bytes-skip);
  wav=(str)resumeAudio;
 }
 if(PlaySoundW(wav,0,7))playingNo=performanceNo;
 else soundOn=0;
}
#define NAME_W L"四小只"
#define CLASS_W L"SnowFriends.Win64.202612.v241"
#define CMD_MEDLEY 57
#define CMD_REPEAT_LOVE 58
#define TRAY_MSG 0x8051
#define BRING_BACK 0x8052
#define POPSTYLE 0x80000000u
#define TOPTOOL 0x08080088u
#define WM_TIMER 0x113
#define WS_EX_TRANSPARENT 32
static Handle self,window,dc,dib,oldBitmap,mutex;
static u32* buffer;
static int stride,rows,ready,visible=1,through,inmenu,exitNow,okTray,iconOwned,scale=1;
static int held=-1,moved,dpi=96;
static ui newShell;
static XY mouseDown;
static Rect work;
static Tray tray;
static double lastTick,frequency,deadline;
static Handle animator;
static int targetHz=120,sampleFrames=0,realFrames=0;
static double sampleStamp;
static double stampSeconds(void){
 iptr stamp;
 if(frequency>0&&QueryPerformanceCounter(&stamp))return stamp/frequency;
 return GetTickCount64()*0.001;
}
static const u16 *names[]={L"大肥鱼  ·  DeepSeek",L"龙娘  ·  GPT",L"猫娘  ·  Gemini",L"大小姐  ·  Claude"};
static const u16 *titles[]={L"自由活动",L"枕头大战",L"你追我赶",L"传彩球",L"双双击掌",L"一起吃饭",L"集体午睡",L"堆雪人  +  打雪仗",L"放鞭炮  +  舞狮拜年",
 L"四小只乐队",L"泡泡大作战",L"雨后彩虹",L"流星许愿",L"阅读下午茶",L"开工摸鱼",L"变小魔法",L"纸飞机接力",
 L"01    翻滚麦克风",L"02    大肥鱼交叉步",L"03    探头摇摆舞",L"04    我真的特别爱你"};
static int steps[]={82,118,158,196};
extern byte icoStart[],icoEnd[];
static void fail(ui code,str reason){
 u16 message[180];
 int n=0;
 for(int i=0;reason[i]&&n<140;i++)message[n++]=reason[i];
 str help=L"\n请把这个窗口截图发给我。\n诊断编号  ";
 for(int i=0;help[i];i++)message[n++]=help[i];
 message[n++]='0'+code/10;
 message[n++]='0'+code%10;
 message[n]=0;
 MessageBoxW(0,message,L"四小只 2.4.1  ·  运行提示",0x10);
 ExitProcess(code);
}
static XY cursor(void){
 XY p={0,0};GetCursorPos(&p);p.x-=work.l;p.y-=work.t;return p;
}
static void prepare(int reset){
 double ox=center,oy=ground,at=t;
 int old=scene,encore=danceAll,loop=repeatLove;
 if(!SystemParametersInfoW(48,0,&work,0)){
  work.l=0;work.t=0;work.r=GetSystemMetrics(0);work.b=GetSystemMetrics(1);
 }
 int w=work.r-work.l,h=work.b-work.t;
 Handle screen=GetDC(0);
 if(screen){int d=GetDeviceCaps(screen,88);if(d>0)dpi=d;
  int hz=GetDeviceCaps(screen,116);
  targetHz=hz>120&&hz<=240?hz:120;
  ReleaseDC(0,screen);}
 double s=mn(steps[scale]*dpi/96.,264);
 if(reset){ox=w-2.49*s;oy=h-0.38*s;}
 held=-1;resetRoom(w,h,s,ox,oy);
 // A change of scale or DPI is a layout change, not a new performance.
 if(!reset&&old>=17){scene=old;t=at;danceAll=encore;repeatLove=loop;}
}
static int ensure(int width,int height){
 if(dib&&width<=stride&&height<=rows)return 1;
 int w=maxInt(stride,(width+63)&~63),h=maxInt(rows,(height+63)&~63);
 BInfo inf={40,w,-h,1,32,0,0,0,0,0,0};
 void* next=0;
 if(w<1||h<1||(u64)w*h>62000000)return 0;
 Handle bmp=CreateDIBSection(dc,&inf,0,&next,0,0);
 if(!bmp||!next)return 0;
 Handle prev=SelectObject(dc,bmp);
 if(!prev){DeleteObject(bmp);return 0;}
 if(!dib)oldBitmap=prev;else DeleteObject(dib);
 dib=bmp;buffer=next;stride=w;rows=h;
 return 1;
}
static int render(double dt){
 clearScene();stepFrame(frozen()?0:dt);soundForFrame();
 int l=maxInt(left-1,0),r=minInt(right+1,(int)W),u=maxInt(top-1,0),b=minInt(bottom+1,(int)H);
 if(l>=r||u>=b||!ensure(r-l,b-u))return 0;
 paint(buffer,stride,b-u,r-l,l,u);
 XY pos0={l+work.l,u+work.t},size={r-l,b-u},src={0,0};
 byte blend[4]={0,0,255,1};
 return UpdateLayeredWindow(window,0,&pos0,&size,dc,&src,0,blend,2);
}
static void togglePass(int val){
 through=okTray?val:0;int ex=GetWindowLongW(window,-20);
 SetWindowLongW(window,-20,through?(ex|WS_EX_TRANSPARENT):(ex&~WS_EX_TRANSPARENT));
}
static void awake(void){
 visible=1;togglePass(0);lastTick=stampSeconds();render(0);
 ShowWindow(window,4);SetWindowPos(window,(Handle)-1,0,0,0,0,0x13);
}
static void addTray(void){
 tray.bytes=sizeof(Tray);tray.wnd=window;tray.flags=7;tray.msg=TRAY_MSG;tray.id=1;
 str note=L"四小只  ·  右键打开菜单，双击恢复互动";
 for(int i=0;note[i];i++)tray.tip[i]=note[i];
 okTray=Shell_NotifyIconW(0,&tray);
 if(!okTray&&ready)awake();
}
// All visible states share the same refresh target, including rest and dragging.
static double framePeriod(void){return visible?1.0/targetHz:0.4;}
static void interval(void){
 double period=framePeriod();
 if(animator){deadline=stampSeconds()+period;return;}
 ui delay=(ui)rnd(period*1000);
 if(!SetTimer(window,1,delay,0))fail(15,L"无法启动动画计时器。");
}
static void add(Handle menu,word id,str txt,int checked){
 AppendMenuW(menu,checked?8:0,id,txt);
}
static void sep(Handle menu){AppendMenuW(menu,0x800,0,0);}
static int digits(u16 *out,int val){
 int n=0;if(val>=10)n=digits(out,val/10);
 out[n++]='0'+(val%10);return n;
}
static void showRates(void){
 u16 result[120];int n=0;
 str start=L"目标刷新  ",unit=L" 帧/秒",info=L"\n最近一秒提交  ",note=L"\n\n这里统计成功提交给系统的画面。\n实际可见帧率还受屏幕刷新率影响。";
 for(int j=0;start[j];j++)result[n++]=start[j];
 n+=digits(result+n,targetHz);
 for(int j=0;unit[j];j++)result[n++]=unit[j];
 for(int j=0;info[j];j++)result[n++]=info[j];
 if(realFrames){n+=digits(result+n,realFrames);for(int j=0;unit[j];j++)result[n++]=unit[j];}
 else{str wait=L"统计中";for(int j=0;wait[j];j++)result[n++]=wait[j];}
 for(int j=0;note[j];j++)result[n++]=note[j];
 result[n]=0;MessageBoxW(window,result,L"四小只 2.4.1  ·  帧率信息",0x40);
}
static void popup(int who){
 if(inmenu||held>=0||exitNow)return;
 inmenu=1;
 Handle menu=CreatePopupMenu(),size=CreatePopupMenu(),classic=CreatePopupMenu(),extras=CreatePopupMenu();
 AppendMenuW(menu,1,0,who>=0?names[who]:L"四小只   •   互动桌宠");
 sep(menu);
 add(menu,CMD_MEDLEY,L"四舞连播",danceAll);
 for(int i=17;i<=20;i++)add(menu,30+i,titles[i],scene==i);
 add(menu,CMD_REPEAT_LOVE,L"单曲循环  ·  我真的特别爱你",repeatLove);
 if(HAVE_TRACKS)add(menu,51,L"舞蹈原声",soundOn);
 if(scene>=17){
  add(menu,53,frozen()?L"继续跳舞":L"暂停舞蹈",0);
  if(frozen())add(menu,54,L"下一帧  ·  1/120 秒",0);
  add(menu,52,L"结束跳舞",0);
 }
 add(menu,55,L"舞蹈特效",danceFX);
 add(menu,56,L"站姿对照",standStill);
 for(int i=9;i<=16;i++)add(extras,30+i,titles[i],scene==i);
 sep(menu);add(menu,7,titles[7],scene==7);add(menu,8,titles[8],scene==8);
 for(int i=1;i<=6;i++)add(classic,i,titles[i],scene==i);
 AppendMenuW(menu,0x10,(word)extras,L"乐队、魔法等八组");
 AppendMenuW(menu,0x10,(word)classic,L"更多互动  ·  经典六组");
 sep(menu);
 add(menu,12,L"自动玩耍",autoPlay&&!quiet);add(menu,13,L"安静陪伴",quiet);
 add(menu,14,L"显示名字",showNames);add(menu,15,L"显示对白",showWords);
 if(okTray)add(menu,16,L"鼠标穿透  ·  双击托盘恢复",through);
 add(size,20,L"迷你",scale==0);add(size,21,L"标准",scale==1);
 add(size,22,L"大号",scale==2);add(size,23,L"特大",scale==3);
 AppendMenuW(menu,0x10,(word)size,L"角色大小");
 add(menu,17,L"全员回到右下角",0);if(okTray)add(menu,18,visible?L"暂时隐藏":L"显示桌宠",0);
 sep(menu);add(menu,29,L"帧率信息",0);add(menu,26,L"玩法与署名",0);add(menu,27,L"退出四小只",0);
 XY p=cursor();SetForegroundWindow(window);
 // TrackPopupMenu pumps messages. Keep the dance clock alive with a
 // temporary window timer while the main deadline loop is suspended.
 int liveMenu=visible&&scene>=17;
 if(liveMenu)SetTimer(window,2,8,0);
 int n=TrackPopupMenu(menu,0x182,p.x+work.l,p.y+work.t,0,window,0);
 if(liveMenu)KillTimer(window,2);
 PostMessageW(window,0,0,0);DestroyMenu(menu);
 if(n==27){inmenu=0;DestroyWindow(window);return;}
 if(n==CMD_MEDLEY){if(!visible)awake();medley();}
 if(n==CMD_REPEAT_LOVE){
  if(!visible)awake();
  if(repeatLove)repeatLove=0;else loopLove();
 }
 if(n==51&&HAVE_TRACKS){
  soundOn=!soundOn;
  if(!soundOn)stopTrack();
  else if(visible)soundForFrame();
 }
 if(n==52)play(0,0,1);
 if(n==53&&scene>=17)pausedNo=frozen()?-1:performanceNo;
 if(n==54&&frozen()){
  clearScene();stepFrame(1.0/120);
  pausedNo=scene>=17?performanceNo:-1;
 }
 if(n==55)danceFX=1-danceFX;
 if(n==56){int use=!standStill;stageQuiet(use);standStill=use;}

 if(n>=39&&n<=50){if(!visible)awake();play(n-30,who,-1);}
 if(n>0&&n<=8){if(!visible)awake();play(n,who,-1);}
 if(n==12){standStill=0;if(quiet){quiet=0;autoPlay=1;}else autoPlay=1-autoPlay;rest=0;autoDelay=0.75;}
 if(n==13)stageQuiet(!quiet);
 if(n==14)showNames=1-showNames;
 if(n==15)showWords=1-showWords;
 if(n==16)togglePass(!through);
 if(n==17){prepare(1);awake();}
 if(n==18){if(visible){stopTrack();if(scene>=17)play(0,0,1);ShowWindow(window,0);visible=0;}else awake();}
 if(n>=20&&n<=23){
  int old=scene,stand=standStill;
  scale=n-20;prepare(0);if(old>0&&old<17)play(old,-1,-1);
  standStill=stand;if(!visible)awake();
 }
 if(n==29||n==26){
  if(visible&&scene>=17)SetTimer(window,2,8,0);
 }
 if(n==29)showRates();
 if(n==26)MessageBoxW(window,L"单击摸头，拖到伙伴身边击掌，快速甩出会弹跳。\n拖动名牌可以移动整组。右键选节目、调整大小或退出。\n双击系统托盘里的大肥鱼可显示桌宠并关闭鼠标穿透。\n\n右键可选四舞连播、暂停和下一帧。默认静音。全程离线。\n选「单曲循环」重播《我真的特别爱你》，再选一次可取消。\n形象原型：上善无形、ZipZipPipe。Q 版参考：SelinLee。\n参照四张角色三视图重新制作动作。\n请仅作个人非商业使用，授权与来源见压缩包说明。",L"四小只 2.4.1  ·  玩法与署名",0x40);
 if(n==29||n==26)KillTimer(window,2);
 if(visible)render(0);
 lastTick=stampSeconds();sampleFrames=0;sampleStamp=lastTick;inmenu=0;interval();
}
static iptr handle(Handle h,ui msg,word w,iptr l){
 if(msg==0x02){
  exitNow=1;stopTrack();KillTimer(h,1);KillTimer(h,2);
  if(okTray)Shell_NotifyIconW(2,&tray);
  PostQuitMessage(0);return 0;
 }
 if(!ready)return DefWindowProcW(h,msg,w,l);
 if(newShell&&msg==newShell){addTray();return 0;}
 if(msg==BRING_BACK){prepare(1);awake();interval();return 0;}
 switch(msg){
 case 0x1a:case 0x7e:case 0x2e0:
  prepare(0);if(visible)render(0);return 0;
 case WM_TIMER:
  if((!inmenu||w==2)&&visible){
   double stamp=stampSeconds();
   if(!render(stamp-lastTick)){
    prepare(1);if(!render(0))fail(16,L"桌面图像更新失败。");
   }
   if(stamp-lastTick>0.35||sampleStamp<=0){sampleStamp=stamp;sampleFrames=0;}
   else{
    sampleFrames++;
    if(stamp-sampleStamp>=1.0){
     realFrames=rnd(sampleFrames/(stamp-sampleStamp));sampleFrames=0;sampleStamp=stamp;
    }
   }
   lastTick=stamp;
  }return 0;
 case 0x84:{
  XY p=cursor();return (through||(held<0&&pick(p.x,p.y)<0))?-1:1;
 }
 case 0x21:return 3;
 case 0x201:{
  XY p=cursor();held=pick(p.x,p.y);moved=0;
  if(held>=0){mouseDown=p;SetCapture(h);}
  return 0;
 }
 case 0x200:
  if(held<0){XY p=cursor();int id=pick(p.x,p.y);greet(id>=0&&id<4?id:-1);}
  if(held>=0){
   XY p=cursor();
   if(!moved&&(ab(p.x-mouseDown.x)>4||ab(p.y-mouseDown.y)>4)){
    dragStart(held,mouseDown.x,mouseDown.y);moved=1;
   }
   if(moved){dragging(p.x,p.y);if(!animator)render(0);}
  }return 0;
 case 0x202:case 0x215:case 0x1f:
  if(held>=0){
   int i=held;held=-1;
   if(moved)releaseDrag();else if(msg==0x202)pat(i%4);
   if(msg!=0x215){ReleaseCapture();}
   interval();render(0);
  }return 0;
 case 0x205:{
  XY p=cursor();int i=pick(p.x,p.y);popup(i<0?-1:i%4);return 0;
 }
 case TRAY_MSG:
  if(l==0x205||l==0x7b)popup(-1);
  else if(l==0x203){awake();interval();}
  return 0;
 case 0x10:DestroyWindow(h);return 0;
 }
 return DefWindowProcW(h,msg,w,l);
}
// Wait on either a precise frame deadline or input. Reuse the outstanding
// one-shot during a burst of mouse motion. The regular WM_TIMER path is a fallback.
static void messageLoop(void){
 Msg m;
 iptr hz=0;
 if(QueryPerformanceFrequency(&hz)&&hz>0){
  frequency=hz;
  animator=CreateWaitableTimerExW(0,0,2,0x100002);
  if(!animator)animator=CreateWaitableTimerExW(0,0,0,0x100002);
 }
 lastTick=stampSeconds();interval();
 double armed=-1;
 while(animator&&!exitNow){
  for(int j=0;j<64&&PeekMessageW(&m,0,0,0,1);j++){
   if(m.message==0x12)return;
   TranslateMessage(&m);DispatchMessageW(&m);
   if(exitNow)return;
  }
  double stamp=stampSeconds();
  if(stamp>=deadline){
   if(visible)handle(window,WM_TIMER,1,0);
   if(exitNow)return;
   double frame=framePeriod();
   deadline+=frame;
   double finish=stampSeconds();
   // Do not add another whole frame of latency when the render itself is late.
   if(deadline<=finish)deadline=finish+0.00012;
   continue;
  }
  if(armed!=deadline){
   iptr delay=-(iptr)((deadline-stamp)*10000000.0)-1;
   if(!SetWaitableTimer(animator,&delay,0,0,0,0))break;
   armed=deadline;
  }
  ui result=MsgWaitForMultipleObjectsEx(1,&animator,0xffffffffu,0x04ff,4);
  if(result==0)armed=-1;
  else if(result!=1)break;
 }
 if(animator){CloseHandle(animator);animator=0;if(exitNow)return;interval();}
 int result;
 while((result=GetMessageW(&m,0,0,0))>0){TranslateMessage(&m);DispatchMessageW(&m);}
 if(result<0)fail(17,L"桌面消息读取失败。");
}
void start(void){
 self=GetModuleHandleW(0);SetProcessDPIAware();
 mutex=CreateMutexW(0,0,L"Local\\SnowFriends.Simple.2026.12.v241");
 if(mutex&&GetLastError()==183){
  Handle prev=FindWindowW(CLASS_W,0);
  if(!prev||!PostMessageW(prev,BRING_BACK,0,0))
   fail(10,L"已有一个四小只正在启动。请稍等片刻，再双击程序召回。");
  CloseHandle(mutex);ExitProcess(0);
 }
 newShell=RegisterWindowMessageW(L"TaskbarCreated");
 tray.icon=CreateIconFromResourceEx(icoStart,(ui)((word)icoEnd-(word)icoStart),1,0x30000,32,32,0);
 if(!tray.icon)tray.icon=LoadIconW(0,(str)32512);else iconOwned=1;
 WClass c={0,handle,0,0,self,tray.icon,LoadCursorW(0,(str)32649),0,0,CLASS_W};
 if(!RegisterClassW(&c))fail(11,L"注册桌宠窗口失败。");
 window=CreateWindowExW(TOPTOOL,CLASS_W,NAME_W,POPSTYLE,0,0,10,10,0,0,self,0);
 if(!window)fail(12,L"无法创建透明桌宠窗口。");
 dc=CreateCompatibleDC(0);if(!dc)fail(13,L"无法创建设备绘图环境。");
 seed=GetTickCount64()%64000+1;prepare(1);
 if(!render(0))fail(14,L"桌宠第一帧未能显示。");
 ready=1;addTray();ShowWindow(window,4);
 messageLoop();
 if(animator)CloseHandle(animator);
 if(dib){SelectObject(dc,oldBitmap);DeleteObject(dib);}DeleteDC(dc);
 if(iconOwned)DestroyIcon(tray.icon);
 if(mutex)CloseHandle(mutex);
 ExitProcess(0);
}
