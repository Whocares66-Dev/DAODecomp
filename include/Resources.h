#pragma once
#include "NoWinClassMacros.h"

#include <windows.h>
#undef GetClassInfo  // windows.h macros: they would rename the engine's GetClassInfo/RegisterClass virtuals (to ...A)
#undef RegisterClass
#include "ECBase/ECString.h"
#undef Yield
#undef FindResource
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
#include "Resource.h"
namespace ECResMan {
 class ResMan { public:
  bool LoadRim(ECBase::ECString*, bool, int, int, int, int, int);  // 0x004C8550; bool: EC::ChunkManager::LoadLayoutChunk tests al (0x005C83A7)
  int GetRimLoadState(ECBase::ECString*);
  void ReleaseResource(void*);
  void* FindResource(void*, void*, int, bool);
  void* FindResource();
  bool HasResource(const ECBase::ECString&);
  char AddSource(const ECBase::ECString*,bool,int,int,int,int,int);
  char ReleaseSource(const ECBase::ECString*);
  void ReleaseRim(const ECBase::ECString&);
 };
 ResMan* Manager();
 ResMan* __stdcall Manager(void*, int, int, int);
}
#include "Stub.h"
namespace Multithreading { void Yield(); DWORD GetCurrentThreadId(); }
struct ResName { int pad0[5]; int unk14; };
extern int DAT_00AF0464;
class CClientExoApp;  // the real class: CClientExoApp.h, included where its members are used
extern DWORD g_graphicsThreadId;
extern CClientExoApp* g_clientExoApp;
class AddInsManager { public: void LoadAddInsXml(bool); static bool __stdcall SetModuleTalkTable(const ECBase::ECString*,int,bool); bool IsModuleAddInEnabled(const ECBase::ECString&); void FindAddInFolder(const ECBase::ECString&, bool*, bool*, bool*); };
void FUN_004C35F0(void*, const wchar_t*, void*);
namespace ECFileAccess { class Aliases { public: static Aliases* Get(); const ECBase::ECString& Find(const ECBase::ECString&); }; }

#else
class Resource;
#endif

class Resources {
public:
    int State();
    int LockSource();
    int UnlockSource();
    ECBase::ECString GetSourceName();
    bool SourceIsRim();
    void* Data();
    int Size();
    ECBase::ECString GetName();
    void Release();
    void Assign(void* other);
    void* Resources_copy(void* other);
    Resources& operator=(const Resources& other);
    static bool WaitLoaded(Resources* self);
    static void* FindNoWait(void* out, void* name, unsigned int mode);
    static void* FindFast(void* out, void* name);
    ~Resources();
    Resources(const Resources& other);
    Resources();
    static Resources FindNoWait(void* name, unsigned int mode);
    static Resources FindFast(void* name);
    static Resources Find(void* name, unsigned int mode);
    static ECBase::ECString __stdcall BuildModulePath(const ECBase::ECString&, unsigned char);
    static void LoadCoreRimFiles();
    static bool AreCoreRimFilesLoaded();
    static unsigned s_coreRimCount;
    static int s_coreRimTags[4];
    static const wchar_t* s_coreRimNames[4];
    static ECBase::ECString __stdcall BuildPackagePath(const ECBase::ECString&);
    static void* __stdcall BuildPackagePath(void*, void*);
    static ECBase::ECString __stdcall BuildPackageFolder(const ECBase::ECString&, const ECBase::ECString&);
    Resource* resource;  // +0x00
};









