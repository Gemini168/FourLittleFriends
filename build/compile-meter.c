// Optional Windows performance probe. Build as a separate program.
// Do not include this file in the release executable.
#define UpdateLayeredWindow measuredPresent
#include "desktop.c"
#undef UpdateLayeredWindow
extern int UpdateLayeredWindow(Handle,Handle,XY*,XY*,Handle,XY*,ui,const byte*,ui);
extern Handle GetStdHandle(int);
extern int WriteFile(Handle,const void*,ui,ui*,void*);
int measuredPresent(Handle hwnd,Handle target,XY *where,XY *size,Handle source,
                    XY *origin,ui key,const byte *blend,ui flags){
    int ok=UpdateLayeredWindow(hwnd,target,where,size,source,origin,key,blend,flags);
    static iptr begin=0,hz=0;
    static int sent=0,errors=0,groups=0;
    iptr tick=0;
    if(groups>=70 || !QueryPerformanceCounter(&tick))return ok;
    if(!begin){ begin=tick;QueryPerformanceFrequency(&hz);return ok; }
    if(ok)sent++;else errors++;
    if(hz>0 && tick-begin>=hz){
        double packet[6]={(tick-begin)/(double)hz,sent,errors,targetHz,scene,t};
        ui bytes=0;
        WriteFile(GetStdHandle(-11),packet,sizeof(packet),&bytes,0);
        sent=errors=0;begin=tick;groups++;
    }
    return ok;
}
