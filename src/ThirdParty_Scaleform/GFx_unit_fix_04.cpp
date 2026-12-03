// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"

// Resolves a target path and creates and attaches a variable load queue entry.
// From src/ThirdParty_Scaleform/0x009542A0_FUN_009542A0.cpp
// FUNCTION: 0x009542A0
void GFxMovieRoot::AddVarLoadQueueEntry(const char *ptarget, const char *purl, GFxLoadQueueEntry::LoadMethod method)
{
    GFxASCharacter *pch = FindTarget(pGlobalContext->CreateString(ptarget));
    GFxLoadQueueEntry *pentry = 0;
    SInt level = -1;
    if (pch)
    {
        GFxSprite *psprite = pch->ToSprite();
        if (psprite)
            level = psprite->GetLevel();
        if (level == -1)
            pentry = new GFxLoadQueueEntry(pch->GetCharacterHandle(), purl, method, true);
    }
    else
    {
        const char *ptail = "";
        level = ParseLevelName(ptarget, &ptail, pLevel0Movie->IsCaseSensitive());
        if (*ptail || level == -1)
            return;
    }
    if (level != -1)
        pentry = new GFxLoadQueueEntry(level, purl, method, true);
    if (pentry)
    {
        if (GetTaskManager())
            AddLoadQueueEntryMT(pentry);
        else
            AddLoadQueueEntry(pentry);
    }
}

// Creates and registers a movie load queue entry from a character or parsed level name.
// From src/ThirdParty_Scaleform/0x00955550_FUN_00955550.cpp
// FUNCTION: 0x00955550
void GFxMovieRoot::AddLoadQueueEntry(const char *ptarget, const char *purl, GASEnvironment *penv,
                                     GFxLoadQueueEntry::LoadMethod method, GASMovieClipLoader *pmovieClipLoader)
{
    GFxASCharacter *pch = penv ? penv->FindTarget(pGlobalContext->CreateString(ptarget))
                               : FindTarget(pGlobalContext->CreateString(ptarget));
    GFxLoadQueueEntry *pentry = 0;
    SInt level = -1;
    if (pch)
    {
        GFxSprite *psprite = pch->ToSprite();
        if (psprite)
            level = psprite->GetLevel();
        if (level == -1)
            pentry = new GFxLoadQueueEntry(pch->GetCharacterHandle(), purl, method);
    }
    else
    {
        const char *ptail = "";
        level = ParseLevelName(ptarget, &ptail, pLevel0Movie->IsCaseSensitive());
        if (*ptail || level == -1)
            return;
    }
    if (level != -1)
        pentry = new GFxLoadQueueEntry(level, purl, method);
    if (pentry)
    {
        pentry->MovieClipLoaderHolder.SetAsObject(reinterpret_cast<GASObject *>(pmovieClipLoader));
        AddMovieLoadQueueEntry(pentry);
    }
}
