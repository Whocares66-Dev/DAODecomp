#include <windows.h>
#include <string.h>
namespace std { class wstring { public: wstring(); wstring(const wchar_t*); wstring(const char*); ~wstring(); int unk0; union { wchar_t* ptr; wchar_t buf[8]; } storage; unsigned size, capacity; }; }
namespace ECBase { class ECString { public: static void __cdecl Format(void*, const wchar_t*, ...); }; }
class ECLog { public: static void __cdecl Log(void*, const wchar_t*, int, unsigned short, const wchar_t*, ...); };
namespace EngineServices { int Get(); void* GetLog(); }
class Stub { public: static bool ReturnFalse(); };
extern "C" int __stdcall FMOD_Memory_Initialize(void*,int,void*,void*,void*,unsigned);
extern "C" int __stdcall FMOD_EventSystem_Create(void*);
void FMODMemoryAllocCallback(); void FMODMemoryReallocCallback(); void FMODMemoryFreeCallback();
void FMODFileOpenCallback(); void FMODFileCloseCallback(); void FMODFileReadCallback(); void FMODFileSeekCallback();
namespace FMOD { class System { public:
 static int __stdcall getDriverCaps(System*,int,unsigned*,int*,int*,int*);
 static int __stdcall setSpeakerMode(System*,int);
 static int __stdcall setDSPBufferSize(System*,unsigned,int);
 static int __stdcall getDriverInfo(System*,int,char*,int,void*);
 static int __stdcall setSoftwareFormat(System*,int,int,int,int,int);
 static int __stdcall setSoftwareChannels(System*,int);
 static int __stdcall setStreamBufferSize(System*,unsigned,int);
 static int __stdcall setAdvancedSettings(System*,void*);
 static int __stdcall setOutput(System*,int);
 static int __stdcall setFileSystem(System*,void*,void*,void*,void*,int);
}; }
class EventSystem { public: virtual int __stdcall init(int,int,void*,void*); virtual void v1(); virtual void v2(); virtual void v3(); virtual int __stdcall set(int); virtual int __stdcall version(unsigned*); virtual void v6(); virtual int __stdcall getSystem(FMOD::System**); };
extern EventSystem* g_fmodEventSystem; extern FMOD::System* g_fmodSystem; extern bool g_fmodUp;
void* __cdecl CreateReverbChannelGroup(const std::wstring&,int,void*,bool);
struct Settings { char pad0[9]; bool unk9; char padA[10]; bool unk14,unk15; char pad16[2]; int unk18,unk1C,unk20,unk24,unk28; };
struct Advanced { int size; int unk4; int unk8; int unkC; int pad[9]; int unk34; int unk38; int unk3C; int unk40; };
namespace EclipsePrivate { class CContentRenderer_FMOD { public: virtual ~CContentRenderer_FMOD(); virtual bool Init(Settings*,bool,void*); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual bool GetSpeakerModeName(ECBase::ECString*); char pad4[0x3c]; int unk40; char pad44[0x58]; bool unk9C; bool LoadAudioCategories(); static DWORD s_initThreadId; }; }
#define LOG(line, message) if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(),L"..\\FMOD\\FMODInterface.cpp",line,0x15,message)
// FUNCTION: 0x005C54B0
bool EclipsePrivate::CContentRenderer_FMOD::Init(Settings* settings, bool flag, void* extra) {
 void* output=extra;
 FMOD_Memory_Initialize(0,0,(void*)FMODMemoryAllocCallback,(void*)FMODMemoryReallocCallback,(void*)FMODMemoryFreeCallback,0x100000);
 FMOD_EventSystem_Create(&g_fmodEventSystem);
 if (!g_fmodEventSystem) { LOG(0x1eb,L"Retrieving FMOD event system failure"); return false; }
 g_fmodEventSystem->getSystem(&g_fmodSystem);
 if (!g_fmodSystem) { LOG(0x1f4,L"Retrieving FMOD interface failure"); return false; }
 unsigned version; g_fmodEventSystem->version(&version);
 if (version < 0x42401) { if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(),L"..\\FMOD\\FMODInterface.cpp",0x200,0x15,L"Error! You are using an old version of FMOD %08x. This program requires %08x\n",version,0x42401); }
 unsigned caps; int speaker=2;
 int result=FMOD::System::getDriverCaps(g_fmodSystem,0,&caps,0,0,&speaker);
 if (settings->unk15) speaker=2;
 if (!result) {
  if (speaker==6 && settings->unk14) speaker=5;
  if (!FMOD::System::setSpeakerMode(g_fmodSystem,speaker)) unk40=speaker;
  std::wstring name("Invalid"); GetSpeakerModeName((ECBase::ECString*)&name);
  if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(),L"..\\FMOD\\FMODInterface.cpp",0x222,0x15,L"Speaker mode: %ls",name.capacity>=8?name.storage.ptr:name.storage.buf);
  if (caps & 2) { FMOD::System::setDSPBufferSize(g_fmodSystem,0x400,10); LOG(0x228,L"Sound hardware emulated! There can be some latency issues!"); }
 }
 char driver[256];
 if (!FMOD::System::getDriverInfo(g_fmodSystem,0,driver,256,0)) {
  if (strstr(driver,"SigmaTel")) FMOD::System::setSoftwareFormat(g_fmodSystem,48000,5,0,0,1);
  else if (settings->unk9) FMOD::System::setSoftwareFormat(g_fmodSystem,48000,2,0,0,2);
 }
 FMOD::System::setSoftwareChannels(g_fmodSystem,settings->unk18);
 g_fmodEventSystem->set(0);
 if (settings->unk20>=0x2000) FMOD::System::setStreamBufferSize(g_fmodSystem,settings->unk20,8);
 Advanced advanced; memset(&advanced,0,sizeof(advanced)); advanced.size=0x44; advanced.unk8=settings->unk24; advanced.unk4=settings->unk28; advanced.unk34=0x400; advanced.unk38=0xc80;
 FMOD::System::setAdvancedSettings(g_fmodSystem,&advanced);
 if (FMOD::System::setOutput(g_fmodSystem,6)) output=0;
 result=g_fmodEventSystem->init(settings->unk1C,0x88,output,0);
 if (result==0x39) { FMOD::System::setSoftwareFormat(g_fmodSystem,48000,2,0,0,1); result=g_fmodEventSystem->init(settings->unk1C,8,output,0); if (result==0x39) { FMOD::System::setSpeakerMode(g_fmodSystem,2); unk40=2; result=g_fmodEventSystem->init(settings->unk1C,8,output,0); } }
 if (!result) { void* a=CreateReverbChannelGroup(L"0_master",0,0,false); if (a) { void* b=CreateReverbChannelGroup(L"1_masterDSP",1,a,true); if (b) for (int i=0;i<2;++i) { std::wstring name; ECBase::ECString::Format(&name,L"%d_slaveDSP",i); CreateReverbChannelGroup(name,i+2,b,true); } } g_fmodUp=true; }
 FMOD::System::setFileSystem(g_fmodSystem,(void*)FMODFileOpenCallback,(void*)FMODFileCloseCallback,(void*)FMODFileReadCallback,(void*)FMODFileSeekCallback,-1);
 unk9C=flag; LoadAudioCategories(); s_initThreadId=GetCurrentThreadId(); return true;
}


