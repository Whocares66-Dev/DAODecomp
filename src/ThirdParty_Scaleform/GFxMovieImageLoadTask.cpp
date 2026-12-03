// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFile.h"
#include "gfx/GImage.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxImageResource.h"
#include "GFxMovieImageLoadTask.h"

static __forceinline GImage *OpenImage(GFile *file, const GFxLoader::FileFormatType &type, GFxLog *log,
                                       GRefCountBaseImpl *jpeg, GRefCountBaseImpl *png)
{
    return GFxImageCreator::LoadBuiltinImage(file, type, 1, log, reinterpret_cast<GFxJpegSupport *>(jpeg),
                                             reinterpret_cast<GFxPNGSupport *>(png));
}

// FUNCTION: 0x009143D0
GFxMovieImageLoadTask::GFxMovieImageLoadTask(GFxMovieDataDef *movieData, GFxMovieDefImpl *movieDef, GFile *source,
                                             GFxLoader::FileFormatType format, GFxLoadStates *states)
    : GFxLoaderTask(states, Id_MovieImageLoad), data(movieData), movie(movieDef), file(source), fileType(format)
{
}

// FUNCTION: 0x00914440
void GFxMovieImageLoadTask::Execute()
{
    GImageInfoBase *image = 0;
    GImage *decoded = OpenImage(file, fileType, pLoadStates->pLog, pLoadStates->pJpegSupport, pLoadStates->pPngSupport);
    if (decoded)
    {
        GUI::ImageCreateInfo info;
        GFxRenderConfig *config = pLoadStates->GetRenderConfig();
        info.type = GFxImageCreateInfo::Input_Image;
        info.image = decoded;
        info.fileInfo = 0;
        info.mode = GFxResource::Use_None;
        info.opener = 0;
        info.log = 0;
        info.jpeg = 0;
        info.png = 0;
        info.render = reinterpret_cast<RenderInfo *>(config);
        info.flag = false;
        info.flag = pLoadStates->IsThreadedLoading();
        image = static_cast<GImageInfoBase *>(pLoadStates->pBindStates->pImageCreator->CreateImage(info));
        if (image)
            imageResource = *new GFxImageResource(image, GFxResource::Use_Bitmap);
    }
    GFxImageResource *resource = static_cast<GFxImageResource *>(imageResource.GetPtr());
    if (resource)
    {
        data->InitImageFileMovieDef(file->GetLength(), resource);
        movie->pBindData->UpdateBindingFrame(data->GetLoadingFrame(), data->GetFileBytes());
        movie->pBindData->SetBindState(GFxMovieDefImpl::BS_Finished | GFxMovieDefImpl::BSF_Frame1Loaded |
                                       GFxMovieDefImpl::BSF_LastFrameLoaded);
    }
    else
        movie->pBindData->SetBindState(GFxMovieDefImpl::BS_Error);
    if (image)
        image->Release();
    if (decoded)
        decoded->Release();
}

// FUNCTION: 0x00915150 GFxMovieImageLoadTask::`scalar deleting destructor'
