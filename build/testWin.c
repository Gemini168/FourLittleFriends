// A small harness for native display/input state testing. It does not call the Windows shell.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../project/desktop.c"
byte icoStart[10],icoEnd[1],danceA[AUDIO_BUFFER],danceB[AUDIO_BUFFER],danceC[AUDIO_BUFFER],danceD[AUDIO_BUFFER];
static int sounding,trackCount;
int PlaySoundW(str wave,Handle mod,ui flags){
 assert(!mod);if(!wave){assert(!flags);sounding=0;return 1;}
 assert(flags==7);sounding=wave==(str)danceA?1:wave==(str)danceB?2:wave==(str)danceC?3:wave==(str)danceD?4:wave==(str)resumeAudio?scene-16:0;
 assert(sounding>0);trackCount++;return 1;
}
static Handle fake=(Handle)351;
static int choice,frameNo,passMode,timerDelay,inTray,shown,nMenu;
static Handler event;
static XY pen;static u64 tick;
static int alive=1;static void *curBmp=(void*)100;
Handle GetModuleHandleW(str x){return fake;}
u64 GetTickCount64(void){return tick;}
void ExitProcess(ui n){assert(!n);exit(0);}
Handle CreateMutexW(void*x,int b,str s){return fake;}
ui GetLastError(void){return 0;}
int CloseHandle(Handle h){return 1;}
int SetProcessDPIAware(void){return 1;}
ui RegisterWindowMessageW(str s){return 0xc601;}
int GetSystemMetrics(int i){return i?1080:1920;}
int SystemParametersInfoW(ui key,ui a,void* ptr,ui b){assert(key==48);*(Rect*)ptr=(Rect){0,0,1920,1040};return 1;}
Handle LoadCursorW(Handle a,str b){return fake;}
Handle LoadIconW(Handle a,str b){return fake;}
Handle CreateIconFromResourceEx(byte*a,ui b,int c,ui d,int e,int f,ui g){return fake;}
int DestroyIcon(Handle x){return 1;}
u16 RegisterClassW(WClass*w){event=w->proc;return 1;}
Handle CreateWindowExW(ui ex,str a,str b,ui style,int x,int y,int w,int h,Handle parent,Handle menu,Handle ins,void* info){assert((ex&0x80000)&&style==0x80000000);return fake;}
iptr DefWindowProcW(Handle h,ui msg,word a,iptr b){return 0;}
int ShowWindow(Handle h,int how){shown=how;return 1;}
int SetWindowPos(Handle a,Handle b,int x,int y,int w,int h,ui f){return 1;}
int DestroyWindow(Handle h){event(h,2,0,0);alive=0;return 1;}
int PostMessageW(Handle a,ui m,word w,iptr l){return 1;}
int TranslateMessage(Msg*m){return 1;} iptr DispatchMessageW(Msg*m){return 0;}
void PostQuitMessage(int x){assert(!x);}
int MessageBoxW(Handle h,str a,str b,ui n){assert(n!=16);return 1;}
int GetCursorPos(XY*p){*p=pen;return 1;}
Handle SetCapture(Handle w){return 0;}int ReleaseCapture(void){event(fake,0x215,0,0);return 1;}
int SetForegroundWindow(Handle a){return 1;}
word SetTimer(Handle h,word id,ui d,void *unused){assert(id==1||id==2);if(id==1)timerDelay=d;return id;}
int KillTimer(Handle h,word id){return 1;}
Handle CreatePopupMenu(void){return fake;}
static int danceItems;
int AppendMenuW(Handle h,ui flags,word id,str text){
 nMenu++;
 if(id>=47&&id<=50) danceItems|=1<<(id-47);
 if(id==CMD_MEDLEY)danceItems|=16;
 if(id==CMD_REPEAT_LOVE)danceItems|=32;
 if(id==51)danceItems|=64;
 return 1;
}
int TrackPopupMenu(Handle h,ui flags,int x,int y,int z,Handle a,Rect*r){
 assert(nMenu>20&&danceItems==(HAVE_TRACKS?127:63));nMenu=danceItems=0;return choice;
}
int DestroyMenu(Handle m){return 1;}
int UpdateLayeredWindow(Handle h,Handle b,XY*dst,XY*sz,Handle dc1,XY*o,ui col,const byte*bf,ui flag){
 assert(h==fake&&dc1==fake&&flag==2&&bf[3]==1&&bf[2]==255);assert(sz->x<=stride&&sz->y<=rows&&frameNo<10000);
 assert(dst->x>=0&&dst->y>=0&&dst->x+sz->x<=1920&&dst->y+sz->y<=1040);
 if(!frameNo){
  unsigned roles=0;
  for(int j=0;j<total;j++)if(list[j].owner>=0&&list[j].owner<4){
    assert(list[j].id/40==list[j].owner);roles|=1<<list[j].owner;
  }
  assert(roles==15);
 }
 frameNo++;
 return 1;
}
int SetWindowLongW(Handle h,int n,int v){passMode=v;return 1;}int GetWindowLongW(Handle h,int n){return passMode;}
Handle CreateCompatibleDC(Handle h){return fake;}
Handle CreateDIBSection(Handle h,BInfo*i,ui c,void**out,Handle b,ui x){assert(i->height<0&&i->bpp==32&&i->planes==1);*out=malloc(i->width*(-i->height)*4);return *out;}
Handle SelectObject(Handle a,Handle b){Handle old=curBmp;curBmp=b;return old;}
int DeleteObject(Handle b){free(b);return 1;}
int DeleteDC(Handle h){return 1;}
int Shell_NotifyIconW(ui n,Tray*p){inTray=(n==0);assert(p->tip[0]!=0);return 1;}
Handle GetDC(Handle h){return fake;}int ReleaseDC(Handle w,Handle h){return 1;}
static int reportedHz=120;
int GetDeviceCaps(Handle h,int n){return n==116?reportedHz:96;}
Handle FindWindowW(str a,str b){return 0;}
static void timerPulses(int n){for(int j=0;j<n;j++){tick+=timerDelay;event(fake,WM_TIMER,1,0);}}
static void menuChoice(int v){choice=v;event(fake,TRAY_MSG,1,0x205);}
static int fastMode=0;
static iptr preciseTick,nextWake;
static int waits=0;
int QueryPerformanceFrequency(iptr *p){*p=10000000;return 1;}
int QueryPerformanceCounter(iptr *p){*p=fastMode?preciseTick:(iptr)tick*10000;return 1;}
Handle CreateWaitableTimerExW(void *attrs,str title,ui a,ui b){assert((a==2||a==0)&&b==0x100002);return fastMode?fake:0;}
int SetWaitableTimer(Handle h,const iptr *delta,int ms,void *apc,void *arg,int resume){
 assert(h==fake&&*delta<0&&ms==0);nextWake=preciseTick-*delta;return 1;
}
int PeekMessageW(Msg*m,Handle w,ui l,ui r,ui flags){
 if(waits==419 && alive)menuChoice(27);
 return 0;
}
ui MsgWaitForMultipleObjectsEx(ui count,Handle*handles,ui ms,ui mask,ui flags){
 assert(count==1&&*handles==fake&&mask==0x4ff&&flags==4);
 assert(nextWake>preciseTick&&waits<430);
 if(waits>=1){
  int dt=10000000/reportedHz;
  assert(nextWake-preciseTick>=dt-2&&nextWake-preciseTick<=dt+2);
 }
 preciseTick=nextWake;waits++;
 if(waits==150||waits==180)menuChoice(13);
 if(waits==202)assert(nextWake>0);
 if(waits>202&&waits%24==0)menuChoice(39+(waits/24)%8);
 if(waits==419)printf("Frame clock checks at %d Hz passed with %d frames.\n",reportedHz,frameNo);
 return 0;
}
int GetMessageW(Msg*msg,Handle h,ui a,ui b){
 assert(ready&&shown&&inTray&&event);
 timerPulses(90);assert(scene==17&&danceAll&&!sounding);printf("Opening dance, %d frames.\n",frameNo);
 pen=(XY){pos[0],base[0]-S*0.50};
 assert(event(fake,0x84,0,0)==1);
 choice=8;event(fake,0x205,0,0);assert(scene==8);timerPulses(220);
 assert(pose[1]==16);timerPulses(427);assert(pose[1]>=18);
 printf("Holiday scenes verified, %d frames.\n",frameNo);
 menuChoice(13);assert(quiet);timerPulses(10);
 pen=(XY){pos[0],base[0]-0.50*S};event(fake,0x201,0,0);assert(held==0);
 pen.x=pos[1];event(fake,0x200,0,0);event(fake,0x202,0,0);assert(!quiet&&scene==4&&grabbed==-1);timerPulses(85);
 menuChoice(17);timerPulses(2);
 pen=(XY){pos[0],base[0]+0.121*S};int before=center;event(fake,0x201,0,0);assert(held==4);
 pen.x-=250;pen.y-=230;event(fake,0x200,0,0);event(fake,0x202,0,0);assert((int)center==before-250);timerPulses(8);
 menuChoice(16);assert(through&&passMode==32);event(fake,TRAY_MSG,1,0x203);assert(!through&&!passMode);
 menuChoice(18);assert(!visible&&!shown);menuChoice(18);assert(visible&&shown);
 menuChoice(23);assert(S==196);menuChoice(20);assert(S==82);menuChoice(21);assert(S==118);
 for(int i=1;i<=20;i++){menuChoice(i<9?i:i+30);timerPulses(15);assert(scene==i&&!repeatLove&&!danceAll);}
 t=11.717;timerPulses(1);assert(!scene&&!repeatLove);
 menuChoice(CMD_REPEAT_LOVE);assert(scene==20&&repeatLove&&!danceAll&&t==0);
 timerPulses(30);int take=performanceNo;double when=t;
 menuChoice(22);assert(t==when&&performanceNo==take&&repeatLove&&scene==20);
 event(fake,0x2e0,0,0);assert(t==when&&performanceNo==take&&repeatLove&&scene==20);
 menuChoice(53);menuChoice(21);assert(frozen()&&t==when&&repeatLove);
 t=11.716;menuChoice(54);
 assert(frozen()&&t>=0&&t<.009&&scene==20&&repeatLove&&performanceNo!=take);
 menuChoice(53);timerPulses(2);assert(!frozen()&&scene==20&&repeatLove);
 when=t;menuChoice(CMD_REPEAT_LOVE);assert(!repeatLove&&scene==20&&t==when);
 t=11.717;timerPulses(1);assert(!scene);
 menuChoice(CMD_REPEAT_LOVE);menuChoice(50);assert(scene==20&&!repeatLove&&!danceAll);
 menuChoice(CMD_REPEAT_LOVE);menuChoice(CMD_MEDLEY);assert(scene==17&&danceAll&&!repeatLove);
 for(int i=17;i<=20;i++){
  t=danceLength(i)-.003;timerPulses(1);
  assert(scene==(i<20?i+1:0)&&!!danceAll==(i<20));
 }
 menuChoice(CMD_MEDLEY);assert(scene==17&&danceAll);
 if(HAVE_TRACKS){
  menuChoice(51);assert(sounding==1&&soundOn&&danceAll);timerPulses(13);assert(trackCount==1);
  t=7.823;timerPulses(1);assert(scene==18&&sounding==2&&danceAll);
  t=14.549;timerPulses(1);assert(scene==19&&sounding==3&&trackCount==3);
  t=12.497;timerPulses(1);assert(scene==20&&danceAll&&sounding==4&&trackCount==4);
  t=11.717;timerPulses(1);assert(!scene&&!danceAll&&!sounding);
  menuChoice(CMD_REPEAT_LOVE);assert(sounding==4&&trackCount==5);
  for(int turn=0;turn<3;turn++){
   int beforeLoop=performanceNo;
   t=11.717;timerPulses(1);
   assert(scene==20&&repeatLove&&sounding==4&&trackCount==6+turn&&performanceNo!=beforeLoop);
  }
  menuChoice(22);menuChoice(21);assert(sounding==4&&trackCount==8);
  menuChoice(52);assert(!sounding&&!scene&&!repeatLove);
  menuChoice(49);assert(scene==19&&sounding==3);timerPulses(6);menuChoice(52);assert(!sounding&&!scene);
  menuChoice(48);assert(sounding==2);menuChoice(18);assert(!visible&&!sounding);menuChoice(18);
  menuChoice(47);timerPulses(4);assert(sounding==1);menuChoice(51);assert(!sounding&&!soundOn);
  menuChoice(47);menuChoice(8);assert(scene==8&&!sounding);
  for(int dance=17;dance<=20;dance++){
   menuChoice(30+dance);
   for(int k=0;k<3;k++){
    double end=wavData[dance-17]/192000.;
    t=k==0?.008:k==1?end*.5:end-.035;
    double saved=t;int previous=performanceNo;
    unsigned hdr=wavHeaders[dance-17],length=wavData[dance-17],skip=(ui)(t*48000)*4;
    byte *src=dance==17?danceA:dance==18?danceB:dance==19?danceC:danceD;
    src[hdr+skip]=0x7a;
    menuChoice(51);assert(t==saved&&sounding==dance-16&&performanceNo==previous);
    unsigned bytes=0;memcpy(&bytes,resumeAudio+hdr-4,4);
    assert(bytes==length-skip&&resumeAudio[hdr]==0x7a);
    menuChoice(51);assert(t==saved&&!sounding&&performanceNo==previous);
   }
  }
  printf("PCM seek verified at start, midpoint and last beat of each dance.\n");
 }
 menuChoice(56);assert(standStill);timerPulses(3);menuChoice(56);assert(!standStill);
 menuChoice(55);assert(!danceFX);menuChoice(55);assert(danceFX);
 menuChoice(CMD_MEDLEY);if(HAVE_TRACKS)menuChoice(51);timerPulses(40);
 menuChoice(53);double markTime=t;timerPulses(14);
 assert(t==markTime&&frozen()&&!sounding);
 menuChoice(54);assert(ab(t-markTime-1./120)<1e-7);
 menuChoice(22);assert(frozen()&&danceAll&&ab(t-markTime-1./120)<1e-7);menuChoice(21);
 menuChoice(53);timerPulses(3);assert(!frozen()&&t>markTime+.01);
 if(HAVE_TRACKS){assert(sounding==1);menuChoice(51);}
 menuChoice(52);assert(!frozen());
 printf("Still, pause, resize, single step and resume tested.\n");
 printf("Four-dance medley, fourth-song repeat, manual selection and track interruption checked.\n");
 assert(timerDelay==8);
 menuChoice(29);assert(realFrames>0);menuChoice(17);autoPlay=0;stageQuiet(0);timerPulses(5);
 pen=(XY){pos[0],base[0]-S*0.5};event(fake,0x201,0,0);assert(held==0);
 pen.x-=18;event(fake,0x200,0,0);timerPulses(3);
 pen.x-=85;pen.y-=68;event(fake,0x200,0,0);event(fake,0x202,0,0);
 assert(thrown==0);timerPulses(341);assert(thrown<0);
 menuChoice(13);assert(quiet);timerPulses(32);assert(!scene);
 menuChoice(27);assert(!alive&&!inTray);printf("All native input, render and menu tests passed (%d updates).\n",frameNo);
 return 0;
}
int main(int argc,char **argv){fastMode=argc>1;if(argc>2)reportedHz=atoi(argv[2]);start();return 1;}
