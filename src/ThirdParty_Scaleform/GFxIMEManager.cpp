// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define GFX_STATUSWINDOW_LEVEL 9997
#define GFX_LANGBAR_LEVEL 9998
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxSprite.h"

// The status window and language bar movies sit next to the candidate list: each has its path (+0x0C..+0x14)
// and its load error message (+0x18..+0x20), read by their loaders (0x009AECB0, 0x009AEFD0) and the Acquire
// methods (0x009AED90, 0x009AF0B0).
class GFxIMEManagerImpl : public GNewOverrideBase
{
  public:
    GFxMovieRoot *pMovie;
    GPtr<GASTextField> pTextField;
    SPInt CursorPosition;
    GFxString CandidateSwfPath;
    GFxString StatusWindowSwfPath;
    GFxString LangBarSwfPath;
    GFxString CandidateSwfErrorMsg;
    GFxString StatusWindowErrorMsg;
    GFxString LangBarErrorMsg;
    bool IMEDisabled;
};

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <windows.h>
#include <new>

void FUN_009AF0B0();

struct Ref
{
    unsigned *p;
    Ref(const Ref &r) : p(r.p)
    {
        InterlockedExchangeAdd((LONG *)(p + 2), 1);
    }
};

struct Str
{
    unsigned *p;
    void FUN_0090F280();
    void FUN_0090F610(const char *, unsigned);
};

struct Handle
{
    int type;
    Ref data;
    unsigned hash;
    Handle(int, Ref);
};


void __fastcall FUN_009AB7B0(GFxTextFormat *);

struct Entry
{
    Handle key;
    GFxTextFormat *value;
    int next;
};

struct TableData
{
    unsigned count, mask;
    int unk8;
    Entry entries[1];
};

struct Pair
{
    Handle *first;
    GFxTextFormat **second;
};

struct Table
{
    TableData *data;
    int FUN_009AA900(const Handle &, unsigned);
    void FUN_009ABAC0(Pair *, unsigned);
};

struct Input
{
    int unk0;
    const char *text;
    unsigned length;
};

// Finds or creates a formatting object for a selector and appends it to the
// array.

struct State;


void __fastcall FUN_00980BF0(State *);


// Copies a value and invokes the embedded object's operation.

__forceinline unsigned Scan(int *p)
{
    unsigned limit = p[1], n = 0;
    int *q = p + 2;
    do
    {
        if (*q != -2)
            break;
        ++n;
        q += 5;
    } while (n <= limit);
    return n;
}

struct FUN_009ADD30
{
    int *items;
    int *Function(int *out);
};

// Finds the first occupied 20-byte entry and returns its owner and index.

class LookupData
{
  public:
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual bool f30(void *, const char *);
    int FUN_0094E080(int);
};

struct Value
{
    int type;
    int unk4;
    double number;
};

typedef struct
{
    int pad[5];
    LookupData **unk14;
} Object;

// Checks the candidate list state and looks up its associated entry.

struct Blob44
{
    int d[11];
};

struct UnknownObject
{
    void FUN_0094D8A0(const Blob44 &source);
};

struct Holder
{
    virtual void v0();
    UnknownObject **unk14;
};

struct Widget
{
    int pad04[4];
    UnknownObject **unk14;
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void Apply(const Blob44 &b);
    bool FUN_009AE730();
    bool FUN_009AE7E0(const Blob44 &b);
};

// Updates the wrapped object with b, then applies it if the check passes.

struct Obj
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60(unsigned *);
    int pad[4];
    Obj **unk14;
    bool FUN_009AE730();
    void Copy(unsigned *);
    bool FUN_009AE820(unsigned *);
};

// Copies through the virtual operation or the referenced object when available.

struct Comparator
{
    int FUN_009AF220(int *item, float key);
};

struct SearchArray
{
    int **items;
    int count;
};

// Binary searches a sorted pointer array by the supplied float key.

struct UnknownAt0
{
    int unk0;
    int unk4;
};

int FUN_009AF3F0(UnknownAt0 *, int, int);

// FUNCTION: 0x009AE7B0
void GFxIMEManager::EnableIME(bool enable)
{
    if (pImpl->IMEDisabled == enable)
    {
        pImpl->IMEDisabled = !pImpl->IMEDisabled;
        OnEnableIME(enable);
    }
}

// From src/ThirdParty_Scaleform/0x009AE7E0_FUN_009AE7E0.cpp
// FUNCTION: 0x009AE7E0
bool Widget::FUN_009AE7E0(const Blob44 &b)
{
    if (*unk14 != 0)
        (*unk14)->FUN_0094D8A0(b);
    if (FUN_009AE730())
    {
        Apply(b);
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009AE820_FUN_009AE820.cpp
// FUNCTION: 0x009AE820
bool Obj::FUN_009AE820(unsigned *out)
{
    if (FUN_009AE730())
    {
        v60(out);
        return true;
    }
    if (*unk14)
    {
        (*unk14)->Copy(out);
        return true;
    }
    return false;
}

// FUNCTION: 0x009AE860
void GFxIMEManager::DoFinalize()
{
    OnFinalize();
    pImpl->pTextField = NULL;
}

// FUNCTION: 0x009AE890
GFxASCharacter *GFxIMEManager::HandleFocus(GFxMovieView *pmovie, GFxASCharacter *poldFocusedItem,
                                           GFxASCharacter *pnewFocusingItem, GFxASCharacter *ptopMostItem)
{
    if (IsMovieActive(pmovie))
    {
        if (poldFocusedItem && poldFocusedItem->GetObjectType() == GASObjectInterface::Object_TextField)
        {
            if (!pnewFocusingItem)
            {
                // Nothing takes the focus: a click on one of the IME movies keeps it on the text field.
                if (ptopMostItem)
                {
                    GFxString path;
                    ptopMostItem->GetAbsolutePath(&path);
                    if (IsCandidateList(path))
                        return poldFocusedItem;
                    if (IsStatusWindow(path))
                        return poldFocusedItem;
                    if (IsLangBar(path))
                        return poldFocusedItem;
                }
                DoFinalize();
            }
            else
            {
                if (pnewFocusingItem->GetObjectType() == GASObjectInterface::Object_TextField)
                {
                }
                DoFinalize();
            }
        }
        EnableIME(pnewFocusingItem && pnewFocusingItem->GetObjectType() == GASObjectInterface::Object_TextField &&
                  static_cast<GASTextField *>(pnewFocusingItem)->IsIMEEnabled());
    }
    return pnewFocusingItem;
}

// FUNCTION: 0x009AE9C0
void GFxIMEManager::OnMouseDown(GFxMovieView *pmovie, int buttonsState, GFxASCharacter *pitemUnderMousePtr)
{
    GUNUSED(buttonsState);
    if (IsMovieActive(pmovie) && pImpl->pTextField && pitemUnderMousePtr == pImpl->pTextField)
        DoFinalize();
}

// FUNCTION: 0x009AE9F0 GFxMovieRoot::GetFocusedCharacter

#pragma inline_depth(0)

// FUNCTION: 0x009AEA70
bool GFxIMEManager::IsTextFieldFocused(GFxASCharacter *ptextfield) const
{
    if (pImpl->pMovie)
    {
        GPtr<GFxASCharacter> pfocusedCh = pImpl->pMovie->GetFocusedCharacter();
        return (pfocusedCh && pfocusedCh->GetObjectType() == GASObjectInterface::Object_TextField &&
                static_cast<GASTextField *>(pfocusedCh.GetPtr())->IsIMEEnabled() && pfocusedCh == ptextfield);
    }
    return false;
}

#pragma inline_depth()

namespace
{
// Loads the IME status window movie and reports its state to the movie.
class StatusWindowLoader : public GASMovieClipLoader
{
    GFxIMEManager *pIMEManager;
    GFxIMEManagerImpl *pImpl;

  public:
    StatusWindowLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv);

    void NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget);
    void NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode, int status);
};

// FUNCTION: 0x009AEBC0
StatusWindowLoader::StatusWindowLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv)
    : GASMovieClipLoader(penv), pIMEManager(pimeManager), pImpl(pimImpl)
{
}

// FUNCTION: 0x009AEBF0
void StatusWindowLoader::NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget)
{
    GUNUSED(penv);
    if (ptarget)
    {
        ptarget->GetResourceMovieDef()->PinResource();
        GFxString path;
        ptarget->GetAbsolutePath(&path);
        pIMEManager->OnStatusWindowLoaded(path.ToCStr());
    }
    else
        pIMEManager->OnStatusWindowLoaded(NULL);
    if (pImpl->pMovie)
    {
        GFxValue v;
        v.SetNumber(2);
        pImpl->pMovie->SetVariable("_global.gfx_ime_status_window_state", v);
    }
}

// FUNCTION: 0x009AECB0
void StatusWindowLoader::NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode,
                                           int status)
{
    GUNUSED3(penv, ptarget, status);
    pImpl->StatusWindowErrorMsg = "Error in loading status window from ";
    pImpl->StatusWindowErrorMsg += pImpl->StatusWindowSwfPath;
    if (pImpl->pMovie)
    {
        GFxString level0Path;
        pImpl->pMovie->GetLevel0Path(&level0Path);
        pImpl->StatusWindowErrorMsg += " at ";
        pImpl->StatusWindowErrorMsg += level0Path;

        GFxValue v;
        v.SetNumber(-1);
        pImpl->pMovie->SetVariable("_global.gfx_ime_status_window_state", v);
    }
    pImpl->StatusWindowErrorMsg += ": ";
    pImpl->StatusWindowErrorMsg += errorCode;
}

} // namespace

// FUNCTION: 0x009AED90
bool GFxIMEManager::AcquireStatusWindow()
{
    if (pImpl->pMovie && pImpl->pMovie->GetLevelMovie(0))
    {
        GFxValue v;
        if (!pImpl->pMovie->GetVariable(&v, "_global.gfx_ime_status_window_state"))
            v.SetNumber(0);
        if (v.GetNumber() < 0)
            return false;
        if (!pImpl->pMovie->GetLevelMovie(GFX_STATUSWINDOW_LEVEL))
        {
            GFxValue v;
            v.SetNumber(1);
            pImpl->pMovie->SetVariable("_global.gfx_ime_status_window_state", v);

            GFxLoadQueueEntry *pentry = new GFxLoadQueueEntry(GFX_STATUSWINDOW_LEVEL, pImpl->StatusWindowSwfPath,
                                                              GFxLoadQueueEntry::LM_None, false, true);
            GPtr<GASMovieClipLoader> clipLoader =
                *new StatusWindowLoader(this, pImpl, pImpl->pMovie->GetLevelMovie(0)->GetASEnvironment());
            pentry->MovieClipLoaderHolder.SetAsObject(clipLoader);
            pImpl->pMovie->AddMovieLoadQueueEntry(pentry);
        }
        return true;
    }
    return false;
}

namespace
{
// Loads the IME language bar movie and reports its state to the movie.
class LangBarLoader : public GASMovieClipLoader
{
    GFxIMEManager *pIMEManager;
    GFxIMEManagerImpl *pImpl;

  public:
    LangBarLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv);

    void NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget);
    void NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode, int status);
};

// FUNCTION: 0x009AEEE0
LangBarLoader::LangBarLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv)
    : GASMovieClipLoader(penv), pIMEManager(pimeManager), pImpl(pimImpl)
{
}

// FUNCTION: 0x009AEF10
void LangBarLoader::NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget)
{
    GUNUSED(penv);
    if (ptarget)
    {
        ptarget->GetResourceMovieDef()->PinResource();
        GFxString path;
        ptarget->GetAbsolutePath(&path);
        pIMEManager->OnLangBarLoaded(path.ToCStr());
    }
    else
        pIMEManager->OnLangBarLoaded(NULL);
    if (pImpl->pMovie)
    {
        GFxValue v;
        v.SetNumber(2);
        pImpl->pMovie->SetVariable("_global.gfx_ime_lang_bar_state", v);
    }
}

// FUNCTION: 0x009AEFD0
void LangBarLoader::NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode, int status)
{
    GUNUSED3(penv, ptarget, status);
    pImpl->LangBarErrorMsg = "Error in loading language bar from ";
    pImpl->LangBarErrorMsg += pImpl->LangBarSwfPath;
    if (pImpl->pMovie)
    {
        GFxString level0Path;
        pImpl->pMovie->GetLevel0Path(&level0Path);
        pImpl->LangBarErrorMsg += " at ";
        pImpl->LangBarErrorMsg += level0Path;

        GFxValue v;
        v.SetNumber(-1);
        pImpl->pMovie->SetVariable("_global.gfx_ime_lang_bar_state", v);
    }
    pImpl->LangBarErrorMsg += ": ";
    pImpl->LangBarErrorMsg += errorCode;
}

} // namespace

// FUNCTION: 0x009AF0B0
bool GFxIMEManager::AcquireLanguageBar()
{
    if (pImpl->pMovie && pImpl->pMovie->GetLevelMovie(0))
    {
        GFxValue v;
        if (!pImpl->pMovie->GetVariable(&v, "_global.gfx_ime_lang_bar_state"))
            v.SetNumber(0);
        if (v.GetNumber() < 0)
            return false;
        if (!pImpl->pMovie->GetLevelMovie(GFX_LANGBAR_LEVEL))
        {
            GFxValue v;
            v.SetNumber(1);
            pImpl->pMovie->SetVariable("_global.gfx_ime_lang_bar_state", v);

            GFxLoadQueueEntry *pentry = new GFxLoadQueueEntry(GFX_LANGBAR_LEVEL, pImpl->LangBarSwfPath,
                                                              GFxLoadQueueEntry::LM_None, false, true);
            GPtr<GASMovieClipLoader> clipLoader =
                *new LangBarLoader(this, pImpl, pImpl->pMovie->GetLevelMovie(0)->GetASEnvironment());
            pentry->MovieClipLoaderHolder.SetAsObject(clipLoader);
            pImpl->pMovie->AddMovieLoadQueueEntry(pentry);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x009AF200
bool GFxIMEManager::ShowLanguageBar(const char *plangBarPath)
{
    GUNUSED(plangBarPath);
    return AcquireLanguageBar();
}

// FUNCTION: 0x009AF210
bool GFxIMEManager::ShowStatusWindow()
{
    return AcquireStatusWindow();
}
