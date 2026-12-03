// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"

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

// From src/ThirdParty_Scaleform/0x009AE730_FUN_009AE730.cpp
// FUNCTION: 0x009AE730
bool __fastcall FUN_009AE730(const GFxIMEManager *self)
{
    if (self->pImpl->pMovie)
    {
        GFxValue v;
        if (!self->pImpl->pMovie->GetVariable(&v, "_global.gfx_ime_candidate_list_state"))
            v.SetNumber(0.0);
        return self->pImpl->pMovie->GetLevelMovie(9999) && v.GetNumber() == 2.0;
    }
    return false;
}
