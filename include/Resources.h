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
#include "AddInsManager.h"
#include "ECFileAccess/Aliases.h"

namespace Multithreading
{
void Yield();
unsigned int GetCurrentThreadId();
} // namespace Multithreading
extern const int DAT_00AF0464;
extern const unsigned int DAT_00AF046C;
class CClientExoApp; // the real class: CClientExoApp.h, included where its
                     // members are used
extern unsigned int g_graphicsThreadId;
extern CClientExoApp *g_clientExoApp;
#else
class Resource;
#endif

class Resources
{
  public:
    int State();
    int LockSource() const;   // 0x004D5540
    int UnlockSource() const; // 0x004D5570
    ECBase::ECString GetSourceName();
    bool SourceIsRim();
    void *Data() const; // 0x004D56D0
    int Size() const;   // 0x004D57B0
    ECBase::ECString GetName();
    void Release();
    void Assign(const Resources *other);
    Resources &operator=(const Resources &other);
    static bool WaitLoaded(Resources *self);
    ~Resources();
    Resources(const Resources &other); // 0x004D58E0
    explicit Resources(Resource *raw); // folded: stores the pointer (0x008C9290)
    Resources();
    static Resources FindNoWait(const ECBase::ECString &name, unsigned int mode); // 0x004D5A50
    static Resources FindFast(const ECBase::ECString &name);                      // 0x004D5A90
    static Resources Find(const ECBase::ECString &name,
                          unsigned int mode); // 0x004D5BA0
    static unsigned s_coreRimCount;
    static int s_coreRimTags[4];
    static const wchar_t *s_coreRimNames[4];
    static ECBase::ECString __stdcall BuildPackagePath(const ECBase::ECString &);
    static ECBase::ECString __stdcall BuildPackageFolder(const ECBase::ECString &, const ECBase::ECString &);
    Resource *resource; // +0x00
};
