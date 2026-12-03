// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GStd.h"
#include "gfx/GTimer.h"
#include <stdlib.h>

// Processes a CSS load queue entry and dispatches the loaded data to its AS object.
// From src/ThirdParty_Scaleform/0x0094E3B0_FUN_0094E3B0.cpp
// FUNCTION: 0x0094E3B0
void GFxMovieRoot::ProcessLoadCSS(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path)
{
    if (pentry->URL.GetLength())
    {
        GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadCSS, pentry->URL, level0Path);
        GFxString fileName;
        pls->BuildURL(&fileName, loc);
        static_cast<GFxASCSSFileLoader *>(pentry->CSSHolder.Loader.GetPtr())
            ->Load(fileName.ToCStr(), pls->GetFileOpener());
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        static_cast<GFxASCSSFileLoader *>(pentry->CSSHolder.Loader.GetPtr())
            ->Init(penv, pentry->CSSHolder.ASObj.ToObject(penv));
    }
}

// Resolves Selection.modalClip to its GFxSprite if still alive.
// From src/ThirdParty_Scaleform/0x0094EB00_FUN_0094EB00.cpp
// FUNCTION: 0x0094EB00
GFxSprite *GFxMovieRoot::GetModalClip()
{
    if (ModalClip)
    {
        GPtr<GFxASCharacter> pchar = ModalClip->ResolveCharacter(this);
        if (pchar)
            return static_cast<GFxSprite *>(pchar.GetPtr());
    }
    return 0;
}

struct GFxTestStreamState : public GFxState
{
    int TestStatus;
    virtual void GetParameter(const char *name, GFxString *val);
    virtual void SetParameter(const char *name, const char *val);
};

// Reads or records an elapsed timer value.
// From src/ThirdParty_Scaleform/0x0094EB80_FUN_0094EB80.cpp
// FUNCTION: 0x0094EB80
UInt64 GFxMovieRoot::GetASTimerMs() const
{
    UInt64 result;
    char buf[64];
    GFxTestStreamState *pstream =
        static_cast<GFxTestStreamState *>(GetStateAddRef(static_cast<GFxState::StateType>(0x20)));
    if (pstream)
    {
        pstream->Release();
        if (!pstream->TestStatus)
        {
            result = GTimer::GetTicks() / 1000 - unkA98;
            gfc_sprintf(buf, 64, "%lld", result);
            pstream->SetParameter("timer", buf);
        }
        else
        {
            GFxString s;
            pstream->GetParameter("timer", &s);
            result = _strtoui64(s.ToCStr(), 0, 10);
        }
    }
    else
    {
        result = GTimer::GetTicks() / 1000 - unkA98;
    }
    return result;
}
