#pragma once
#include "NoWinClassMacros.h"

#include <windows.h>
#undef GetClassInfo // windows.h macros: they would rename the engine's
                    // GetClassInfo/RegisterClass virtuals (to ...A)
#undef RegisterClass
#include "ECBase/ECString.h"
#undef Yield
#undef FindResource
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
#include "Resource.h"
#include "ECResMan/ResMan.h"
#include "Stub.h"
namespace Multithreading
{
void Yield();
unsigned int GetCurrentThreadId();
} // namespace Multithreading
struct ResName
{
    int pad0[5];
    int unk14;
};
extern const int DAT_00AF0464;
class CClientExoApp; // the real class: CClientExoApp.h, included where its
                     // members are used
extern unsigned int g_graphicsThreadId;
extern CClientExoApp *g_clientExoApp;
#include "AddInsManager.h"
void FUN_004C35F0(void *, const wchar_t *, void *);
#include "ECFileAccess/Aliases.h"

#else
class Resource;
#endif

class Resources
{
  public:
    int State();
    int LockSource();
    int UnlockSource();
    ECBase::ECString GetSourceName();
    bool SourceIsRim();
    void *Data();
    int Size();
    ECBase::ECString GetName();
    void Release();
    void Assign(void *other);
    Resources &operator=(const Resources &other);
    static bool WaitLoaded(Resources *self);
    static void *FindNoWait(void *out, void *name, unsigned int mode);
    static void *FindFast(void *out, void *name);
    ~Resources();
    Resources(const Resources &other); // 0x004D58E0
    explicit Resources(Resource *raw); // folded: stores the pointer (0x008C9290)
    Resources();
    static Resources FindNoWait(void *name, unsigned int mode);
    static Resources FindNoWait(const ECBase::ECString &name, unsigned int mode); // 0x004D5A50
    static Resources FindFast(void *name);
    static Resources Find(void *name, unsigned int mode);
    static Resources Find(const ECBase::ECString &name,
                          unsigned int mode);               // 0x004D5BA0
    bool AreCoreRimFilesLoaded();
    static unsigned s_coreRimCount;
    static int s_coreRimTags[4];
    static const wchar_t *s_coreRimNames[4];
    static ECBase::ECString __stdcall BuildPackagePath(const ECBase::ECString &);
    static void *__stdcall BuildPackagePath(void *, void *);
    static ECBase::ECString __stdcall BuildPackageFolder(const ECBase::ECString &, const ECBase::ECString &);
    Resource *resource; // +0x00
};
