#include "gfx/GRefCount.h"
#include "GFxImageCreator.h"
#include "gfx/GFile.h"
#include "gfx/GImage.h"
#include "GFxLog.h"
#include "GFxJpegSupport.h"
#include "GFxPNGSupport.h"
#include "GImageInfo.h"

void *FUN_00416D80(unsigned int);

__forceinline void *operator new(size_t n, bool) throw()
{
    void *p = GMemory::Alloc(n);
    if (p)
    {
        ((int *)p)[1] = 0x56471e89;
        ((int *)p)[2] = 0x9fe1234a;
    }
    return p;
}

__forceinline void *operator new(size_t n, int) throw()
{
    return FUN_00416D80(n);
}

static __forceinline void ReleaseImage(GImage *image)
{
    image->Release();
}

static __forceinline void AddImage(GImage *image)
{
    image->AddRef();
}

static __forceinline void ReleaseTexture(GTexture *p)
{
    p->Release();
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

// From src/ThirdParty_Scaleform/0x0090C8B0_GFxImageCreator_CreateImage.cpp
// FUNCTION: 0x0090C8B0
void *GFxImageCreator::CreateImage(GUI::ImageCreateInfo &ci)
{
    GImage *image;
    int width, height;
    switch (ci.type)
    {
    default:
        return ::new (true) GImageInfo((GImage *)0, false);
    case 2: {
        char *path = ci.data->path;
        GFile *file = ci.opener->Open(path + 12);
        if (!file)
            return 0;
        image = LoadBuiltinImage(file, ci.data->type, ci.mode, ci.log, ci.jpeg, ci.png);
        if (!image)
        {
            ReleaseImage((GImage *)file);
            return 0;
        }
        width = ci.data->width;
        height = ci.data->height;
        ReleaseImage((GImage *)file);
        break;
    }
    case 1:
        image = ci.image;
        if (image)
            AddImage(image);
        width = image->Width;
        height = image->Height;
        break;
    }
    GImageInfo *result;
    if (KeepImageBindData)
    {
        result = ::new (true) GImageInfo(image, width, height, false);
        ReleaseImage(image);
        return result;
    }
    GRenderer *renderer;
    RenderInfo *render = ci.render;
    if (!render)
        goto failed;
    renderer = render->renderer;
    if (!renderer)
        goto failed;
    if (render->flags & 0x10000)
    {
        result = ::new (0) GImageInfo(image, width, height, false);
        goto done;
    }
    if (ci.flag && !(render->flags & 0x100000))
    {
        result = ::new (0) GImageInfo(image, width, height, true);
        goto done;
    }
    {
        GTexture *texture = renderer->CreateTexture();
        if (texture)
        {
            if (texture->InitTexture(image, width, height))
            {
                GImageInfo *result = ::new (0) GImageInfo(texture, width, height);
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
GFxImageCreator *CreateGFxImageCreatorForVtable()
{
    return new GFxImageCreator;
}
