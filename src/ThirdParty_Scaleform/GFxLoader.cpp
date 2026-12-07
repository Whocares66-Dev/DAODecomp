// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFunctions.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GRefCount.h"
#include "GFxImageCreator.h"
#include "gfx/GFile.h"
#include "gfx/GImage.h"
#include "GFxLog.h"
#include "GFxJpegSupport.h"
#include "GFxPNGSupport.h"
#include "GImageInfo.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxRenderConfig.h"
#include "GFxLoaderFunctions.h"
class GImageInfoBase;

static inline void ReleaseImage(GImage *image)
{
    image->Release();
}

static inline void AddImage(GImage *image)
{
    image->AddRef();
}

static __forceinline void ReleaseTexture(GTexture *p)
{
    p->Release();
}

// FUNCTION: 0x0090C320 GFxSharedState::`scalar deleting destructor'

// FUNCTION: 0x0090C340 GFxLoaderImpl::GetTagLoader

// Combines the parent path and the file name, inserting a separator when needed.
// FUNCTION: 0x0090C580
void GFxURLBuilder::DefaultBuildURL(GFxString *ppath, const LocationInfo &loc)
{
    if (IsPathAbsolute(loc.FileName.ToCStr()))
    {
        *ppath = loc.FileName;
        return;
    }
    UPInt length = loc.ParentPath.GetSize();
    if (length > 0)
    {
        *ppath = loc.ParentPath;
        int last = loc.ParentPath.ToCStr()[length - 1];
        if (last != '\\' && last != '/')
            *ppath += "/";
        *ppath += loc.FileName;
        return;
    }
    *ppath = loc.FileName;
}

// FUNCTION: 0x0090C3A0
bool GFxURLBuilder::IsPathAbsolute(const char *path)
{
    if (!path || !*path)
        return true;
    int c = GUTF8Util::DecodeNextChar(&path);
    if (c == '/' || c == '\\')
        return true;
    while (c)
    {
        if (c == ':')
        {
            c = GUTF8Util::DecodeNextChar(&path);
            if (c == '/' || c == '\\')
                return true;
        }
        else if (c == '/' || c == '\\')
        {
            return false;
        }
        c = GUTF8Util::DecodeNextChar(&path);
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0090C400_GFxLoader_GFxLoader.cpp
// FUNCTION: 0x0090C400
GFxLoader::~GFxLoader()
{
    if (pImpl)
        pImpl->Release();
    if (pStrongResourceLib)
        pStrongResourceLib->Release();
}

// From src/ThirdParty_Scaleform/0x0090C440_FUN_0090C440.cpp
// The SDK's GFxLoaderImpl::CheckTagLoader is inlined here and its GetTagLoader
// is not (0x0090C340); the game's returns an int.
// FUNCTION: 0x0090C440 GFxLoader::CheckTagLoader
int GFxLoader::CheckTagLoader(int tagType) const
{
    if (pImpl != 0)
        return pImpl->CheckTagLoader(tagType);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090C470_GFxLoader_CreateMovie.cpp
// FUNCTION: 0x0090C470
GFxMovieDef *GFxLoader::CreateMovie(const char *pfilename, UInt loadConstants)
{
    if (pfilename != 0 && *pfilename != 0 && pImpl != 0)
        return pImpl->CreateMovie(pfilename, loadConstants);
    return 0;
}

// FUNCTION: 0x0090C4E0 GFxLogBase<GFxLog>::LogMessage

// FUNCTION: 0x0090C520 GFxLoader::`vector deleting destructor'

// FUNCTION: 0x0090C600
bool FUN_0090C600(GFxString *pathArg)
{
    SPInt iVar;
    for (iVar = SPInt(pathArg->GetLength()) - 1; iVar >= 0; --iVar)
    {
        UInt32 charVar = pathArg->GetCharAt(iVar);
        if ((charVar == '/') || (charVar == '\\'))
        {
            *pathArg = pathArg->Substring(0, iVar + 1);
            break;
        }
    }
    return (iVar >= 0);
}

// Decodes the image file with the decoder its format names and reports a missing one.
// FUNCTION: 0x0090C680
GImage *GFxImageCreator::LoadBuiltinImage(GFile *file, int type, int mode, GFxLog *log, GFxJpegSupport *jpeg,
                                          GFxPNGSupport *png)
{
    GImage *result = 0;
    switch (type)
    {
    case 13:
        result = GImage::ReadTga(file, mode == 3 ? GImage::Image_A_8 : GImage::Image_None);
        break;
    case 14:
        result = GImage::ReadDDS(file);
        break;
    case 10:
        if (!jpeg)
        {
            if (log)
                log->LogMessage("Unable to load JPEG at URL \"%s\" - libjpeg not included\n", file->GetFilePath());
        }
        else
            result = jpeg->ReadJpeg(file);
        break;
    case 11:
        if (!png)
        {
            if (log)
                log->LogMessage("Unable to load PNG at URL \"%s\" - GFxPNGState not set\n", file->GetFilePath());
        }
        else
            result = png->ReadPng(file);
        break;
    default:
        if (log)
            log->LogMessage("Default image loader failed to load '%s'", file->GetFilePath());
    }
    return result;
}

// From src/ThirdParty_Scaleform/0x0090C7A0_GFxLoader_GFxLoader.cpp
// FUNCTION: 0x0090C7A0
GFxLoader::GFxLoader(const GPtr<GFxFileOpener> &fileOpener, const GPtr<GFxZlibSupport> &zlibSupport,
                     const GPtr<GFxJpegSupport> &jpegSupport)
{
    pStrongResourceLib = new GFxResourceLib;
    pImpl = new GFxLoaderImpl(pStrongResourceLib);
    if (pImpl)
    {
        SetFileOpener(fileOpener);
        SetParseControl(GPtr<GFxParseControl>(*new GFxParseControl));
        SetZlibSupport(zlibSupport);
        SetJpegSupport(jpegSupport);
    }
}

// FUNCTION: 0x0090C8B0
GImageInfoBase *GFxImageCreator::CreateImage(const GFxImageCreateInfo &ci)
{
    GImage *image;
    int width, height;
    switch (ci.Type)
    {
    default:
        return new GImageInfo((GImage *)0, false);
    case GFxImageCreateInfo::Input_File: {
        GFile *file = ci.pFileOpener->OpenFile(ci.pFileInfo->FileName.ToCStr());
        if (!file)
            return 0;
        image = LoadBuiltinImage(file, ci.pFileInfo->Format, ci.Use, ci.pLog, ci.pJpegSupport, ci.pPngSupport);
        if (!image)
        {
            ReleaseImage((GImage *)file);
            return 0;
        }
        width = ci.pFileInfo->TargetWidth;
        height = ci.pFileInfo->TargetHeight;
        ReleaseImage((GImage *)file);
        break;
    }
    case GFxImageCreateInfo::Input_Image:
        image = ci.pImage;
        if (image)
            AddImage(image);
        width = image->Width;
        height = image->Height;
        break;
    }
    GImageInfo *result;
    if (KeepImageBindData)
    {
        result = new GImageInfo(image, width, height, false);
        ReleaseImage(image);
        return result;
    }
    GRenderer *renderer;
    GFxRenderConfig *render = ci.pRenderConfig;
    if (!render)
        goto failed;
    renderer = render->GetRenderer();
    if (!renderer)
        goto failed;
    if (render->GetRendererCapBits() & GRenderer::Cap_CanLoseData)
    {
        result = new GImageInfo(image, width, height, false);
        goto done;
    }
    if (ci.ThreadedLoading && !(render->GetRendererCapBits() & GRenderer::Cap_ThreadedTextureCreation))
    {
        result = new GImageInfo(image, width, height, true);
        goto done;
    }
    {
        GTexture *texture = renderer->CreateTexture();
        if (texture)
        {
            if (texture->InitTexture(image, width, height))
            {
                GImageInfo *result = new GImageInfo(texture, width, height);
                ReleaseTexture(texture);
                ReleaseImage(image);
                return result;
            }
            ReleaseTexture(texture);
            ReleaseImage(image);
            return 0;
        }
    }
failed:
    ReleaseImage(image);
    return 0;
done:
    ReleaseImage(image);
    return result;
}

// ICF-folded with GFxMovieDefImpl::GetSharedImpl (0x009185E0).
GFxSharedState *GFxLoader::GetSharedImpl() const
{
    return pImpl;
}
