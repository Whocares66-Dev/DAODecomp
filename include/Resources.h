#pragma once

#include <windows.h>
#undef Yield
#undef FindResource
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
namespace std {
struct wstring {
    unsigned unk0; wchar_t buffer[8]; unsigned size; unsigned capacity;
    wstring(); wstring(const wchar_t*); wstring(const wstring&); ~wstring();
    wstring& operator=(const wstring&); wstring operator+(const wchar_t*) const;
    wstring& append(const wstring&); wstring& append(const wchar_t*);
};
}
class ResourceIndex { public: bool FUN_004C0F10(std::wstring*, int); };
class ResourceWrapper { public: int unk0; ResourceIndex index; };
namespace ECResMan {
 class ResourceSource { public: int unk0; std::wstring name; bool Lock(bool); bool Unlock(); };
 class ResMan { public:
  void LoadRim(std::wstring*, bool, int, int, int, int, int);
  int GetRimLoadState(std::wstring*);
  void ReleaseResource(void*);
  void* FindResource(void*, void*, int, bool);
  void* FindResource();
 };
 ResMan* Manager();
 ResMan* __stdcall Manager(void*, int, int, int);
}
class Resource {
public:
 std::wstring name;
 union { ECResMan::ResourceSource* source; ResourceWrapper* wrapper; };
 char pad20[0x10]; int size;
 int UpdateLoadState(); void* GetBuffer(); void AddReference();
};
class Stub { public: static void NoOp(int); void* SetDword_0x0(unsigned int); void* ClearDword_0x0(); };
namespace ECBase { class ECString { public: int pad[6]; void Assign(const wchar_t*); }; }
namespace Multithreading { void Yield(); DWORD GetCurrentThreadId(); }
struct ResName { int pad0[5]; int unk14; };
extern int DAT_00AF0464;
class CClientExoApp { public: int GetGameMode(); };
extern DWORD g_graphicsThreadId;
extern CClientExoApp* g_clientExoApp;
class AddInsManager { public: bool IsModuleAddInEnabled(const std::wstring&); void FindAddInFolder(const std::wstring&, bool*, bool*, bool*); };
class EclipseGame { public: static EclipseGame* Get(); AddInsManager* GetAddInManager(); };
std::wstring ConcatWString(const wchar_t*, const std::wstring&);
void FUN_004C35F0(void*, const wchar_t*, void*);
namespace ECFileAccess { class Aliases { public: static Aliases* Get(); const std::wstring& Find(const std::wstring&); }; }

#else
class Resource;
#endif

class Resources {
public:
    int State();
    int LockSource();
    int UnlockSource();
    std::wstring GetSourceName();
    bool SourceIsRim();
    void* Data();
    int Size();
    std::wstring GetName();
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
    static std::wstring __stdcall BuildModulePath(const std::wstring&, unsigned char);
    static void LoadCoreRimFiles();
    static bool AreCoreRimFilesLoaded();
    static unsigned s_coreRimCount;
    static int s_coreRimTags[4];
    static const wchar_t* s_coreRimNames[4];
    static std::wstring __stdcall BuildPackagePath(const std::wstring&);
    static void* __stdcall BuildPackagePath(void*, void*);
    static std::wstring __stdcall BuildPackageFolder(const std::wstring&, const std::wstring&);
    Resource* resource;  // +0x00
};









