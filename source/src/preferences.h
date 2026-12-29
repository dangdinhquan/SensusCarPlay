#pragma once
namespace preferences {
enum : unsigned { BaseWidth=748, BaseHeight=856 };
enum : unsigned { SpeedOff=0, SpeedOn=1, SpeedUser=2 };
enum : unsigned { FPS30=30, FPS45=45 };
struct Values { unsigned scale,speedLimit,fps; bool showManeuvers,showCompass; };
static Values defaults() { return {100,SpeedUser,FPS30,true,false}; }
static bool valid(const Values &v) { return (v.scale==100 || v.scale==120 || v.scale==150) && v.speedLimit<=SpeedUser && (v.fps==FPS30 || v.fps==FPS45); }
static unsigned width(const Values &v) { return ((BaseWidth*v.scale+100)/200)*2; }
static unsigned height(const Values &v) { return ((BaseHeight*v.scale+100)/200)*2; }
static void path(wchar_t *to,const wchar_t *base) { wsprintfW(to,L"%sdata\\settings.bin",base); }
static Values load(const wchar_t *base) {
    wchar_t file[320]; path(file,base);
    HANDLE h=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
    if(h==INVALID_HANDLE_VALUE) return defaults();
    unsigned char data[6]={}; DWORD got=0;
    const bool read=ReadFile(h,data,sizeof data,&got,0) && (got==5 || got==sizeof data);
    CloseHandle(h);
    Values v=defaults();
    if(read && ((got==5 && data[0]==1) || (got==sizeof data && data[0]==2)) &&
       (data[2]==0 || data[2]==1) && data[3]<=SpeedUser && data[4]<=1) {
        v.scale=data[1]==0 ? 100 : data[1]==1 ? 120 : data[1]==2 ? 150 : 0;
        v.showManeuvers=data[2]!=0; v.speedLimit=data[3]; v.showCompass=data[4]!=0;
        if(got==sizeof data) v.fps=data[5];
        if(valid(v)) return v;
    }
    ihu_log(L"[settings] invalid settings file; using defaults");
    return v;
}
static bool save(const wchar_t *base,const Values &v) {
    if(!valid(v)) return false;
    wchar_t file[320]; path(file,base);
    HANDLE h=CreateFileW(file,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
    if(h==INVALID_HANDLE_VALUE) return false;
    const unsigned char data[]={2,(unsigned char)(v.scale==100 ? 0 : v.scale==120 ? 1 : 2),(unsigned char)v.showManeuvers,(unsigned char)v.speedLimit,(unsigned char)v.showCompass,(unsigned char)v.fps};
    DWORD put=0;
    const bool ok=WriteFile(h,data,sizeof data,&put,0) && put==sizeof data && FlushFileBuffers(h);
    CloseHandle(h);
    return ok;
}
}
