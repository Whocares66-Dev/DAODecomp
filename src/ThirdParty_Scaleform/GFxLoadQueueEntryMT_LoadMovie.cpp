// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00953A30
GFxLoadQueueEntryMT_LoadMovie::GFxLoadQueueEntryMT_LoadMovie(GFxLoadQueueEntry *entry, GFxMovieRoot *root)
    : GFxLoadQueueEntryMT(entry, root), NewCharId(GFxCharacterDef::CharId_EmptyMovieClip), CharSwitched(false),
      BytesLoaded(0), FirstFrameLoaded(false)
{
    bool stripped = false;
    if (pQueueEntry->pCharacter)
    {
        pOldChar = pQueueEntry->pCharacter->ResolveCharacter(pMovieRoot);
        if (pOldChar)
            stripped = (pOldChar->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;
        NewCharId = pOldChar->GetId();
    }
    else
    {
        SInt level = pQueueEntry->Level;
        if (level != -1)
        {
            GFxMovieRoot *movie = pMovieRoot;
            if (movie->GetLevelMovie(level))
                stripped = (movie->GetLevelMovie(level)->GetResourceMovieDef()->GetSWFFlags() &
                            GFxMovieInfo::SWF_Stripped) != 0;
            else if (movie->GetLevelMovie(0))
                stripped =
                    (movie->GetLevelMovie(0)->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;
        }
    }
    pPreloadTask = *new GFxMoviePreloadTask(pMovieRoot, pQueueEntry->URL, stripped, entry->QueitOpen);
    pMovieRoot->GetTaskManager()->AddTask(pPreloadTask);
}

// FUNCTION: 0x00953BA0
GFxLoadQueueEntryMT_LoadMovie::~GFxLoadQueueEntryMT_LoadMovie()
{
}

// FUNCTION: 0x009552C0 GFxLoadQueueEntryMT_LoadMovie::`scalar deleting destructor'

// FUNCTION: 0x0094F790
bool GFxLoadQueueEntryMT_LoadMovie::IsPreloadingFinished()
{
    return pPreloadTask->IsDone();
}

// FUNCTION: 0x00958780
bool GFxLoadQueueEntryMT_LoadMovie::LoadFinished()
{
    if (pQueueEntry->Canceled)
        return true;

    if (!pPreloadTask->IsDone())
        return false;

    if (pQueueEntry->pCharacter && !pOldChar)
        return true;

    GFxSprite *prootMovie = pMovieRoot->GetLevelMovie(0);
    if (!prootMovie)
        return true;

    GASEnvironment *penv = prootMovie->GetASEnvironment();
    GASMovieClipLoader *pmovieClipLoader = (GASMovieClipLoader *)pQueueEntry->MovieClipLoaderHolder.ToObject(penv);
    bool checkExtensions = penv->CheckExtensions();

    GFxMovieDefImpl *pmovieDef = pPreloadTask->GetMoiveDefImpl();
    if (!pmovieDef)
    {
        if (pQueueEntry->pCharacter)
        {
            GFxASCharacter *pparent = pOldChar->GetParent();
            if (!pparent)
                return true;

            GFxCharacterCreateInfo ccinfo = pparent->GetResourceMovieDef()->GetCharacterCreateInfo(
                GFxResourceId(GFxCharacterDef::CharId_EmptyMovieClip));
            GPtr<GFxASCharacter> pnewChar =
                *(GFxASCharacter *)ccinfo.pCharDef->CreateCharacterInstance(pparent, NewCharId, ccinfo.pBindDefImpl);
            pnewChar->SetCreateFrame(pOldChar->GetCreateFrame());
            pnewChar->SetDepth(pOldChar->GetDepth());
            if (!pOldChar->HasInstanceBasedName())
                pnewChar->SetName(pOldChar->GetName());
            pparent->ReplaceChildCharacterOnLoad(pOldChar, pnewChar);
            pOldChar = pnewChar;
        }
        else if (pQueueEntry->Level != -1)
        {
            pOldChar = pMovieRoot->GetLevelMovie(pQueueEntry->Level);
        }

        if (pmovieClipLoader)
            pmovieClipLoader->NotifyOnLoadError(penv, pOldChar, "URLNotFound", 0);
        if (pQueueEntry->Level != -1)
            pMovieRoot->ReleaseLevelMovie(pQueueEntry->Level);
        return true;
    }

    if (!CharSwitched)
    {
        GFxASCharacter *pparent = NULL;
        if (pQueueEntry->Level != -1)
        {
            pMovieRoot->ReleaseLevelMovie(pQueueEntry->Level);
            NewCharId = GFxResourceId(0x40000);
        }
        else if (pQueueEntry->pCharacter)
        {
            pparent = pOldChar->GetParent();
            if (!pparent)
                return true;
        }

        GPtr<GFxSprite> pnewChar =
            *new GFxSprite(pmovieDef->GetDataDef(), pmovieDef, pMovieRoot, pparent, NewCharId, true);
        pnewChar->SetPlayState(GFxMovie::Stopped);
        if (!checkExtensions)
            pnewChar->SetNoAdvanceLocalFlag();

        if (pQueueEntry->pCharacter)
        {
            pnewChar->SetCreateFrame(pOldChar->GetCreateFrame());
            pnewChar->SetDepth(pOldChar->GetDepth());
            if (!pOldChar->HasInstanceBasedName())
                pnewChar->SetName(pOldChar->GetName());
            pparent->ReplaceChildCharacter(pOldChar, pnewChar);
        }
        else
        {
            pnewChar->SetLevel(pQueueEntry->Level);
            pMovieRoot->SetLevelMovie(pQueueEntry->Level, pnewChar);
            pMovieRoot->LevelClipsChanged = false;
        }

        pOldChar = pnewChar;
        if (pmovieClipLoader)
        {
            pmovieClipLoader->NotifyOnLoadStart(penv, pOldChar);
            BytesLoaded = pmovieDef->GetBytesLoaded();
            pmovieClipLoader->NotifyOnLoadProgress(penv, pOldChar, BytesLoaded, pmovieDef->GetFileBytes());
        }
        CharSwitched = true;
    }

    if (BytesLoaded != pmovieDef->GetBytesLoaded() && pmovieClipLoader)
    {
        BytesLoaded = pmovieDef->GetBytesLoaded();
        pmovieClipLoader->NotifyOnLoadProgress(penv, pOldChar, BytesLoaded, pmovieDef->GetFileBytes());
    }

    if (checkExtensions && !FirstFrameLoaded &&
        (pmovieDef->pBindData->GetBindStateFlags() & GFxMovieDefImpl::BSF_Frame1Loaded))
    {
        GFxSprite *ptarget =
            (pQueueEntry->Level == -1) ? (GFxSprite *)pOldChar.GetPtr() : pMovieRoot->GetLevelMovie(pQueueEntry->Level);
        if (ptarget)
        {
            ptarget->SetPlayState(GFxMovie::Playing);
            ptarget->SetRootNodeLoadingStat(pmovieDef->GetBytesLoaded(), pmovieDef->GetLoadingFrame());
            ptarget->ExecuteFrame0Events();
            pMovieRoot->DoActions();
            if (pmovieClipLoader)
                pmovieClipLoader->NotifyOnLoadInit(penv, ptarget);
        }
        FirstFrameLoaded = true;
    }

    if ((pmovieDef->pBindData->GetBindState() & (GFxMovieDefImpl::BS_InProgress | GFxMovieDefImpl::BS_Finished)) >=
        GFxMovieDefImpl::BS_Finished)
    {
        if (pmovieDef->pBindData->GetBindState() & GFxMovieDefImpl::BS_Finished)
        {
            GFxSprite *ptarget;
            if (pQueueEntry->Level == -1)
            {
                ptarget = (GFxSprite *)pOldChar.GetPtr();
                pMovieRoot->ResolveStickyVariables(ptarget);
            }
            else
            {
                ptarget = pMovieRoot->GetLevelMovie(pQueueEntry->Level);
            }
            if (ptarget)
            {
                if (!checkExtensions)
                    ptarget->ClearNoAdvanceLocalFlag();
                if (pmovieClipLoader)
                    pmovieClipLoader->NotifyOnLoadComplete(penv, ptarget, 0);
                if (!FirstFrameLoaded)
                {
                    ptarget->SetPlayState(GFxMovie::Playing);
                    ptarget->SetRootNodeLoadingStat(pmovieDef->GetBytesLoaded(), pmovieDef->GetLoadingFrame());
                    ptarget->ExecuteFrame0Events();
                    pMovieRoot->DoActions();
                    if (pmovieClipLoader)
                        pmovieClipLoader->NotifyOnLoadInit(penv, ptarget);
                }
                FirstFrameLoaded = true;
            }
        }
        else if (pmovieClipLoader)
        {
            if (pmovieDef->GetLoadState() == GFxMovieDataDef::LS_LoadError)
                pmovieClipLoader->NotifyOnLoadError(penv, pOldChar, "Error", 0);
            else
                pmovieClipLoader->NotifyOnLoadError(penv, pOldChar, "Canceled", 0);
        }
        return true;
    }

    return false;
}

// FUNCTION: 0x0094D2A0 GFxASCharacter::SetNoAdvanceLocalFlag
