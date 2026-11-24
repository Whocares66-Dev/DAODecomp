#pragma once

#include <windows.h>
#include "ECBase/ECString.h"
#undef Yield
#undef FindResource
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
class ResourceIndex { public: bool FUN_004C0F10(ECBase::ECString*, int); };
class ResourceWrapper { public: int unk0; ResourceIndex index; };
namespace ECResMan {
 class ResourceSource { public: int unk0; ECBase::ECString name; bool Lock(bool); bool Unlock(); };
 class ResMan { public:
  void LoadRim(ECBase::ECString*, bool, int, int, int, int, int);
  int GetRimLoadState(ECBase::ECString*);
  void ReleaseResource(void*);
  void* FindResource(void*, void*, int, bool);
  void* FindResource();
 };
 ResMan* Manager();
 ResMan* __stdcall Manager(void*, int, int, int);
}
class Resource {
public:
 ECBase::ECString name;
 union { ECResMan::ResourceSource* source; ResourceWrapper* wrapper; };
 char pad20[0x10]; int size;
 int UpdateLoadState(); void* GetBuffer(); void AddReference();
};
class Stub { public: static void NoOp(int); void* SetDword_0x0(unsigned int); void* ClearDword_0x0(); };
namespace Multithreading { void Yield(); DWORD GetCurrentThreadId(); }
struct ResName { int pad0[5]; int unk14; };
extern int DAT_00AF0464;
class CClientExoApp { public: int GetGameMode(); };
extern DWORD g_graphicsThreadId;
extern CClientExoApp* g_clientExoApp;
class AddInsManager { public: bool IsModuleAddInEnabled(const ECBase::ECString&); void FindAddInFolder(const ECBase::ECString&, bool*, bool*, bool*); };
class EclipseGame { public: static EclipseGame* Get(); AddInsManager* GetAddInManager(); };
ECBase::ECString ConcatWString(const wchar_t*, const ECBase::ECString&);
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









