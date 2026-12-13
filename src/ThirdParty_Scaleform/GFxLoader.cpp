// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// GFx loader, URL resolution and image creation (0x0090C320..0x0090C8B0).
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

// FUNCTION: 0x0090C320 GFxSharedState::`scalar deleting destructor'

// FUNCTION: 0x0090C340 GFxLoaderImpl::GetTagLoader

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

// FUNCTION: 0x0090C400
GFxLoader::~GFxLoader()
{
    if (pImpl)
        pImpl->Release();
    if (pStrongResourceLib)
        pStrongResourceLib->Release();
}

// FUNCTION: 0x0090C440 GFxLoader::CheckTagLoader
int GFxLoader::CheckTagLoader(int tagType) const
{
    if (pImpl)
        return pImpl->CheckTagLoader(tagType);
    return 0;
}

// FUNCTION: 0x0090C470
GFxMovieDef *GFxLoader::CreateMovie(const char *pfilename, UInt loadConstants)
{
    if (pfilename && *pfilename && pImpl)
        return pImpl->CreateMovie(pfilename, loadConstants);
    return 0;
}

// FUNCTION: 0x0090C4E0 GFxLogBase<GFxLog>::LogMessage

// FUNCTION: 0x0090C520 GFxLoader::`vector deleting destructor'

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
        int last = loc.ParentPath[length - 1];
        if (last != '\\' && last != '/')
            *ppath += "/";
        *ppath += loc.FileName;
        return;
    }
    *ppath = loc.FileName;
}

// Retain the directory, including its final separator.
// FUNCTION: 0x0090C600
bool GFxURLBuilder::ExtractFilePath(GFxString *path)
{
    SPInt i;
    for (i = SPInt(path->GetLength()) - 1; i >= 0; --i)
    {
        UInt32 ch = path->GetCharAt(i);
        if ((ch == '/') || (ch == '\\'))
        {
            *path = path->Substring(0, i + 1);
            break;
        }
    }
    return i >= 0;
}

// FUNCTION: 0x0090C680
GImage *GFxImageCreator::LoadBuiltinImage(GFile *file, GFxFileConstants::FileFormatType type,
                                          GFxResource::ResourceUse use, GFxLog *log, GFxJpegSupport *jpeg,
                                          GFxPNGSupport *png)
{
    GImage *result = 0;
    switch (type)
    {
    case GFxFileConstants::File_TGA:
        result = GImage::ReadTga(file, use == GFxResource::Use_FontTexture ? GImage::Image_A_8 : GImage::Image_None);
        break;
    case GFxFileConstants::File_DDS:
        result = GImage::ReadDDS(file);
        break;
    case GFxFileConstants::File_JPEG:
        if (!jpeg)
        {
            if (log)
                log->LogMessage("Unable to load JPEG at URL \"%s\" - libjpeg not included\n", file->GetFilePath());
        }
        else
            result = jpeg->ReadJpeg(file);
        break;
    case GFxFileConstants::File_PNG:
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

// FUNCTION: 0x0090C7A0
GFxLoader::GFxLoader(const GPtr<GFxFileOpener> &fileOpener, const GPtr<GFxZlibSupport> &zlibSupport,
                     const GPtr<GFxJpegSupport> &jpegSupport)
{
    pStrongResourceLib = new GFxResourceLib;
    pImpl = new GFxLoaderImpl(pStrongResourceLib);
    if (pImpl)
    {
        SetFileOpener(fileOpener);
        SetParseControl(GPtr<GFxParseControl>(new GFxParseControl, GPtr<GFxParseControl>::Adopt));
        SetZlibSupport(zlibSupport);
        SetJpegSupport(jpegSupport);
    }
}

// FUNCTION: 0x0090C8B0
GImageInfoBase *GFxImageCreator::CreateImage(const GFxImageCreateInfo &ci)
{
    GPtr<GImage> image;
    int width, height;
    switch (ci.Type)
    {
    default:
        return new GImageInfo;
    case GFxImageCreateInfo::Input_File: {
        GPtr<GFile> file(ci.pFileOpener->OpenFile(ci.pFileInfo->FileName.ToCStr()), GPtr<GFile>::Adopt);
        if (!file)
            return 0;
        image.AdoptPtr(LoadBuiltinImage(file, ci.pFileInfo->Format, ci.Use, ci.pLog, ci.pJpegSupport, ci.pPngSupport));
        if (!image)
            return 0;
        width = ci.pFileInfo->TargetWidth;
        height = ci.pFileInfo->TargetHeight;
        break;
    }
    case GFxImageCreateInfo::Input_Image:
        image = ci.pImage;
        width = image->Width;
        height = image->Height;
        break;
    }

    if (KeepImageBindData)
        return new GImageInfo(image, width, height, false);

    GFxRenderConfig *render = ci.pRenderConfig;
    if (!render)
        return 0;
    GRenderer *renderer = render->GetRenderer();
    if (!renderer)
        return 0;

    if (render->GetRendererCapBits() & GRenderer::Cap_CanLoseData)
        return new GImageInfo(image, width, height, false);

    if (ci.ThreadedLoading && !(render->GetRendererCapBits() & GRenderer::Cap_ThreadedTextureCreation))
        return new GImageInfo(image, width, height, true);

    GPtr<GTexture> texture(renderer->CreateTexture(), GPtr<GTexture>::Adopt);
    if (texture)
    {
        if (texture->InitTexture(image, width, height))
            return new GImageInfo(texture, width, height);
        return 0;
    }
    return 0;
}

// ICF-folded with GFxMovieDefImpl::GetSharedImpl (0x009185E0).
GFxSharedState *GFxLoader::GetSharedImpl() const
{
    return pImpl;
}
