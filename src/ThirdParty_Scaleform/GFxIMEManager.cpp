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

// 0x009AE730: DAOAddressLibrary still names this GFxIMEHelper::IsCandidateListActive;
// it is GFxIMEManager::IsCandidateListLoaded() const.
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
bool GFxIMEManager::SetCandidateListStyle(const GFxIMECandidateListStyle &st)
{
    if (pImpl->pMovie)
        pImpl->pMovie->SetIMECandidateListStyle(st);
    if (FUN_009AE730(this))
    {
        OnCandidateListStyleChanged(st);
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009AE820_FUN_009AE820.cpp
// FUNCTION: 0x009AE820
bool GFxIMEManager::GetCandidateListStyle(GFxIMECandidateListStyle *pst) const
{
    if (FUN_009AE730(this))
    {
        OnCandidateListStyleRequest(pst);
        return true;
    }
    if (pImpl->pMovie)
    {
        pImpl->pMovie->GetIMECandidateListStyle(pst);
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

namespace
{
#pragma inline_depth()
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

} // namespace
// FUNCTION: 0x009AEAE0 std::ghash_set<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf> >::clear

// FUNCTION: 0x009AEB50 GASMovieClipLoader::~GASMovieClipLoader

// FUNCTION: 0x009AEBB0 GASMovieClipLoader::GetObjectType

namespace
{
// FUNCTION: 0x009AEBC0
StatusWindowLoader::StatusWindowLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv)
    : GASMovieClipLoader(penv), pIMEManager(pimeManager), pImpl(pimImpl)
{
}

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

// FUNCTION: 0x009AEBF0
inline void StatusWindowLoader::NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget)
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
inline void StatusWindowLoader::NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode,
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
// FUNCTION: 0x009AEEE0
LangBarLoader::LangBarLoader(GFxIMEManager *pimeManager, GFxIMEManagerImpl *pimImpl, GASEnvironment *penv)
    : GASMovieClipLoader(penv), pIMEManager(pimeManager), pImpl(pimImpl)
{
}

// FUNCTION: 0x009AEF10
inline void LangBarLoader::NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget)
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
inline void LangBarLoader::NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode,
                                             int status)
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
// Shared ICF stub (0x0048D0A0).
void GFxIMEManager::OnMouseUp(GFxMovieView *, int, GFxASCharacter *)
{
}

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
