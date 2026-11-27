// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

static GFxString GFx_MakeGfxUrl(const GFxString& url)
{
    GFxString res;
    if (url.GetSize() > 4 && GFxString::CompareNoCase(url.ToCStr() + url.GetSize() - 4, ".swf") == 0)
    {
        res = url;
        res.Resize(res.GetSize() - 4);
        res += ".gfx";
    }
    return res;
}

GFxSprite* GFxMovieRoot::GetLevelMovie(SInt level) const
{
    for (UPInt i = 0; i < MovieLevels.size(); i++)
    {
        if (MovieLevels[i].Level == level)
            return MovieLevels[i].pSprite;
    }
    return 0;
}

// FUNCTION: 0x00958CE0
void GFxMovieRoot::ProcessLoadMovieClip(GFxLoadQueueEntry *pentry, GFxLoadStates* pls, const GFxString& level0Path)
{
    GFxString urlStr(pentry->URL), urlStrGfx;
    GPtr<GFxASCharacter> poldChar;
    GFxASCharacter* pparent = 0;
    GFxResourceId newCharId(GFxCharacterDef::CharId_EmptyMovieClip);

    GFxLog* plog = pls->GetLog();
    UInt loadFlags = pLevel0Def->GetLoadFlags();

    GPtr<GFxMovieDefImpl> pdefImpl;
    GPtr<GFxSprite> pnewChar;

    bool stripped = false;

    if (pentry->pCharacter)
    {
        if (!(poldChar = pentry->pCharacter->ResolveCharacter(this)))
            return;
        if ((pparent = poldChar->GetParent()) == 0)
            return;
        stripped = (poldChar->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;
        newCharId = poldChar->GetId();
    }
    else if (pentry->Level != -1)
    {
        if (GetLevelMovie(pentry->Level))
            stripped = (GetLevelMovie(pentry->Level)->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;
        else if (GetLevelMovie(0))
            stripped = (GetLevelMovie(0)->GetResourceMovieDef()->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0;

        ReleaseLevelMovie(pentry->Level);
        newCharId = GFxResourceId(GFxResourceId::InvalidId);
    }
    else
    {
        return;
    }

    UInt fileLength = 0;
    if (stripped)
        urlStrGfx = GFx_MakeGfxUrl(urlStr);

    if (urlStr.GetLength())
    {
        bool bilinear = false;
        bool isImage = false;
        if (urlStr[0] == 'i' || urlStr[0] == 'I')
        {
            GFxString lurl = urlStr.ToLower();
            if (lurl.Substring(0, 6) == "img://")
            {
                bilinear = true;
                isImage = true;
            }
            else if (lurl.Substring(0, 8) == "imgps://")
            {
                isImage = true;
            }
        }

        if (isImage)
        {
            GPtr<GFxImageLoader> pimageLoader = pSharedState->GetImageLoader();
            GPtr<GFxImageResource> pimageRes = *GFxLoaderImpl::LoadMovieImage(urlStr.ToCStr(), pimageLoader, plog);
            if (pimageRes)
                pdefImpl = *CreateImageMovieDef(pimageRes, bilinear, urlStr.ToCStr(), pls);
            else if (plog)
                plog->LogError("LoadMovieImageCallback failed to load image \"%s\"\n", urlStr.ToCStr());
        }
        else
        {
            UInt lf = loadFlags | GFxLoader::LoadImageFiles | GFxLoader::LoadWaitCompletion;
            if (pentry->QueitOpen)
                lf |= GFxLoader::LoadQuietOpen;

            if (urlStrGfx.GetLength() > 0)
            {
                GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadMovie, urlStrGfx, level0Path);
                pdefImpl = *GFxLoaderImpl::CreateMovie_LoadState(pls, loc, lf);
            }
            if (!pdefImpl)
            {
                GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadMovie, urlStr, level0Path);
                pdefImpl = *GFxLoaderImpl::CreateMovie_LoadState(pls, loc, lf);
            }
            if (pdefImpl)
                fileLength = pdefImpl->GetFileBytes();
            else if (plog && !pentry->QueitOpen)
                plog->LogError("Error loading URL \"%s\"\n", urlStr.ToCStr());
        }

        if (pdefImpl)
            pnewChar = *new GFxSprite(pdefImpl->GetDataDef(), pdefImpl, this, pparent, newCharId, true);
    }

    bool loadSuccess = (pnewChar.GetPtr() != 0);

    if (pentry->Level == -1)
    {
        if (!pnewChar)
        {
            GFxCharacterCreateInfo ccinfo = pparent->GetResourceMovieDef()->GetCharacterCreateInfo(GFxResourceId(GFxCharacterDef::CharId_EmptyMovieClip));
            pnewChar = *static_cast<GFxSprite*>(ccinfo.pCharDef->CreateCharacterInstance(pparent, newCharId, ccinfo.pBindDefImpl));
        }
        if (pnewChar)
        {
            pnewChar->SetCreateFrame(poldChar->GetCreateFrame());
            pnewChar->SetDepth(poldChar->GetDepth());
            if (!poldChar->HasInstanceBasedName())
                pnewChar->SetName(poldChar->GetName());
            pparent->ReplaceChildCharacter(poldChar, pnewChar);
            ResolveStickyVariables(pnewChar);
        }
    }
    else
    {
        if (pnewChar)
        {
            pnewChar->SetLevel(pentry->Level);
            SetLevelMovie(pentry->Level, pnewChar);
            LevelClipsChanged = false;
            ResolveStickyVariables(pnewChar);
        }
        if (!pLevel0Movie && plog)
        {
            plog->LogError("_level0 unloaded - no further playback possible\n");
            return;
        }
    }

    GASEnvironment* penv = pLevel0Movie->GetASEnvironment();
    GASMovieClipLoader* pmcl = static_cast<GASMovieClipLoader*>(pentry->MovieClipLoaderHolder.ToObject(penv));
    if (loadSuccess)
    {
        if (pmcl)
        {
            pmcl->NotifyOnLoadStart(penv, pnewChar);
            pmcl->NotifyOnLoadProgress(penv, pnewChar, fileLength, fileLength);
            pmcl->NotifyOnLoadComplete(penv, pnewChar, 0);
        }
        pnewChar->ExecuteFrame0Events();
        DoActions();
        if (pmcl)
            pmcl->NotifyOnLoadInit(penv, pnewChar);
    }
    else
    {
        if (pmcl)
        {
            if (urlStr.GetLength())
                pmcl->NotifyOnLoadError(penv, pnewChar, "URLNotFound", 0);
            else
                pmcl->NotifyOnLoadError(penv, pnewChar, "Unknown error", 0);
        }
    }
}
