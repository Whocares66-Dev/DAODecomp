// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxImageResource.h"

// FUNCTION: 0x009A5610
GASBitmapData *GASBitmapData::LoadBitmap(GASEnvironment *penv, const GFxString &linkageId)
{
    GASBitmapData *pobj = NULL;
    GPtr<GFxMovieDefImpl> pdefImpl = penv->GetTarget()->GetResourceMovieDef();
    if (pdefImpl)
    {
        const char *pidStr = linkageId.ToCStr();
        bool userImageProtocol = false;

        if (pidStr[0] == 'i' || pidStr[0] == 'I')
        {
            GFxString urlLowerCase = linkageId.ToLower();
            if (urlLowerCase.Substring(0, 6) == "img://")
                userImageProtocol = true;
            else if (urlLowerCase.Substring(0, 8) == "imgps://")
                userImageProtocol = true;
        }

        if (userImageProtocol)
        {
            GFxSharedState *pshared = penv->GetMovieRoot()->pSharedState.GetPtr();
            GPtr<GFxImageResource> pimageRes =
                *GFxLoaderImpl::LoadMovieImage(pidStr, pshared->GetImageLoader(), pshared->GetLog());
            if (pimageRes)
            {
                pobj = new GASBitmapData(penv);
                pobj->SetImage(penv, pimageRes);
            }
            else
            {
                penv->LogScriptWarning("GASBitmapData::LoadBitmap: LoadMovieImageCallback failed "
                                       "to load image \"%s\"\n",
                                       pidStr);
            }
        }
        else
        {
            GFxResourceBindData rbd;
            bool failed;
            {
                GFxString key(linkageId.ToCStr());
                failed = !pdefImpl->GetExportedResource(&rbd, key);
            }
            if (failed)
                return NULL;
            if (rbd.pResource->GetResourceType() != GFxResource::RT_Image)
                return NULL;
            GFxImageResource *pimageRes = static_cast<GFxImageResource *>(rbd.pResource.GetPtr());
            if (pimageRes)
            {
                pobj = new GASBitmapData(penv);
                pobj->SetImage(penv, pimageRes);
            }
        }
    }
    return pobj;
}
