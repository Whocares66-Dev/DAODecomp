// The original translation unit of the object 0x00A27950..0x00A28440 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/GTextureD3D9Impl.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"
#include "Graphics/Texture2D.h"
#include "Graphics/TextureInternal.h"
#include <string.h>
#include "Renderer/ScaleformRenderer.h"
#include "SmartData/Attribute.h"
#include "TexManager/TextureManager.h"

void __cdecl SoftwareResample(void *dst, int dstWidth, int dstHeight, int dstPitch, void *src, int srcWidth,
                              int srcHeight, int srcPitch, int bytesPerPixel);

namespace Renderer
{
void __cdecl MipDownsample2xA8(int *width, int *height, unsigned char *pixels);

}

namespace
{
typedef SmartData::Attribute<void *> TextureAttribute;

__forceinline void RemoveTextureNode(GRendererNode *node)
{
    reinterpret_cast<GRendererNode *>(node->pPrev)->pNext = node->pNext;
    node->pNext->pPrev = node->pPrev;
    node->pPrev = 0;
    node->pNext = 0;
}

} // namespace

#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "LocString.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "C2DASource.h"
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "CRules.h"
#include "GUI/GUISystem.h"
#include "CClientExoApp.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "ECBase/ECDynArray.h"
#include "GUI/HighlightInfo.h"
#include "ECResMan/ResMan.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "ECFileAccess/Aliases.h"
#include "EclipseGame.h"
#include "GUI/DragonAgeGUISystem.h"
#include "LockerUploadRequest.h"
#include "OnlineFeatures.h"
#include "PopupData.h"

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern const unsigned int g_crc32Table[256];

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

namespace CharGen
{
extern wchar_t *s_rimNames[2];

extern unsigned s_rimCount;

void ReleaseRims();

} // namespace CharGen

// FUNCTION: 0x00A27950
int Renderer::GTextureD3D9Impl::GetFormat()
{
    if (d3dTexture != 0)
        return static_cast<Graphics::TextureInternal *>(d3dTexture)->vf2C();
    return -1;
}

// From src/GUI/0x00A27970_SoftwareResample.cpp
// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(unsigned char *dst, int dstWidth, int dstHeight, int dstPitch, const unsigned char *src,
                             int srcWidth, int srcHeight, int srcPitch, int mode);

// FUNCTION: 0x00A27970
void __cdecl SoftwareResample(void *dst, int dstWidth, int dstHeight, int dstPitch, void *src, int srcWidth,
                              int srcHeight, int srcPitch, int bytesPerPixel)
{
    switch (bytesPerPixel)
    {
    case 1:
        ResampleImage(reinterpret_cast<unsigned char *>(dst), dstWidth, dstHeight, dstPitch,
                      reinterpret_cast<const unsigned char *>(src), srcWidth, srcHeight, srcPitch, 3);
        return;
    case 3:
        ResampleImage(reinterpret_cast<unsigned char *>(dst), dstWidth, dstHeight, dstPitch,
                      reinterpret_cast<const unsigned char *>(src), srcWidth, srcHeight, srcPitch, 2);
        return;
    case 4:
        ResampleImage(reinterpret_cast<unsigned char *>(dst), dstWidth, dstHeight, dstPitch,
                      reinterpret_cast<const unsigned char *>(src), srcWidth, srcHeight, srcPitch, 1);
        return;
    }
}

// FUNCTION: 0x00A27A20
void Renderer::GTextureD3D9Impl::Update(int level, int count, const UpdateRect *rects, const GImageBase *image)
{
    if (!d3dTexture && !CallRecreate())
        return;

    Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    for (int index = 0; index < count; ++index)
    {
        GRect<int> rect = rects[index].src;
        GPoint<int> point = rects[index].dest;
        GSize<int> size(rect.Width(), rect.Height());
        GRect<int> dest(point.x, point.y, point.x + size.Width, point.y + size.Height);
        Graphics::LockedRect locked;
        driver->vfunction91(d3dTexture, reinterpret_cast<void *>(level), &dest, &locked, 0);
        for (int row = 0; row < size.Height; ++row)
            memcpy(static_cast<UByte *>(locked.bits) + locked.pitch * row,
                   image->pData + ((rect.Top + row) * image->Pitch + image->GetBytesPerPixel() * rect.Left),
                   image->GetBytesPerPixel() * size.Width);
        driver->UploadTextureLevel(d3dTexture, level, &dest.Left, reinterpret_cast<int>(&locked), 0);
    }
}

// FUNCTION: 0x00A27B60
Renderer::GTextureD3D9Impl::GTextureD3D9Impl(void *renderer)
    : GTextureImplNode(&static_cast<ScaleformRenderer *>(renderer)->textures), uvLeft(0.0f), uvTop(0.0f), uvRight(1.0f),
      uvBottom(1.0f)
{
    this->renderer = renderer;
    height = 0;
    width = 0;
    resource = static_cast<void *>(0);
    d3dTexture = 0;
}

// FUNCTION: 0x00A27C00
void Renderer::GTextureD3D9Impl::ReleaseTexture()
{
    if (d3dTexture != 0)
    {
        if (resource.target != 0)
        {
            resource = static_cast<void *>(0);
            d3dTexture = 0;
            return;
        }
        Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
        driver->DestroyTexture(d3dTexture);
        d3dTexture = 0;
    }
}

// FUNCTION: 0x00A27C40
void Renderer::GTextureD3D9Impl::RemoveFromRenderer()
{
    if (d3dTexture)
    {
        ReleaseTexture();
        height = 0;
        width = 0;
    }
    renderer = 0;
    AddRef();
    CallOnChange(2);
    if (pNext)
        RemoveTextureNode(this);
    Release();
}

// FUNCTION: 0x00A27CB0
bool Renderer::GTextureD3D9Impl::InitTextureFromResource(void *textureHandle, int newWidth, int newHeight)
{
    if (d3dTexture != 0)
    {
        ReleaseTexture();
        height = 0;
        width = 0;
    }
    Multithreading::SynchSafePointer<void> &handle =
        *static_cast<Multithreading::SynchSafePointer<void> *>(textureHandle);
    if (handle.IsValid())
    {
        width = newWidth;
        height = newHeight;
        resource = handle;
        d3dTexture = static_cast<TextureAttribute *>(handle.Get())->Get();
    }
    CallOnChange(0);
    return true;
}

// FUNCTION: 0x00A27D10
bool Renderer::GTextureD3D9Impl::InitTexture(GImageBase *image, int targetWidth, int targetHeight)
{
    if (d3dTexture)
    {
        ReleaseTexture();
        width = height = 0;
    }
    if (!image || !image->pData)
    {
        CallOnChange(0);
        return true;
    }

    UInt bytesPerPixel = 0;
    int textureFormat;

    if (image->Format == GImage::Image_ARGB_8888)
    {
        bytesPerPixel = 4;
        textureFormat = 3;
    }
    else if (image->Format == GImage::Image_RGB_888)
    {
        bytesPerPixel = 3;
        textureFormat = 3;
    }
    else if (image->Format == GImage::Image_A_8)
    {
        bytesPerPixel = 1;
        textureFormat = 5;
    }
    else
    {
        return false;
    }

    width = (targetWidth == 0) ? image->Width : targetWidth;
    height = (targetHeight == 0) ? image->Height : targetHeight;

    UInt widthLevels = 1, heightLevels = 1;
    UInt texWidth = 1;
    while (texWidth < image->Width)
    {
        texWidth <<= 1;
        widthLevels++;
    }
    UInt texHeight = 1;
    while (texHeight < image->Height)
    {
        texHeight <<= 1;
        heightLevels++;
    }
    UInt levelsNeeded = GTL::gmax<UInt>(widthLevels, heightLevels);

    GPtr<GImage> resampleImage;

    if (texWidth != image->Width || texHeight != image->Height || image->Format == GImage::Image_RGB_888)
    {
        if (resampleImage =
                *new GImage(((image->Format == GImage::Image_RGB_888) ? GImage::Image_ARGB_8888 : image->Format),
                            texWidth, texHeight))
        {
            if (texWidth != image->Width || texHeight != image->Height)
            {
                SoftwareResample(resampleImage->pData, texWidth, texHeight, resampleImage->Pitch, image->pData,
                                 image->Width, image->Height, image->Pitch, bytesPerPixel);
            }
            else if (image->Format == GImage::Image_RGB_888)
            {
                for (UInt y = 0; y < texHeight; y++)
                {
                    UByte *scanline = image->GetScanline(y);
                    UByte *dest = resampleImage->GetScanline(y);
                    for (UInt x = 0; x < texWidth; x++)
                    {
                        dest[x * 4 + 0] = scanline[x * 3 + 0];
                        dest[x * 4 + 1] = scanline[x * 3 + 1];
                        dest[x * 4 + 2] = scanline[x * 3 + 2];
                        dest[x * 4 + 3] = 255;
                    }
                }
            }
            if (image->MipMapCount > 1)
            {
                levelsNeeded = 1;
            }
        }
    }

    GImageBase *sourceImage = resampleImage ? resampleImage.GetPtr() : image;

    if (sourceImage->Format == GImage::Image_ARGB_8888)
    {
        for (UInt y = 0; y < sourceImage->Height; y++)
        {
            UByte *scanline = sourceImage->GetScanline(y);
            for (UInt x = 0; x < sourceImage->Width; x++)
            {
                UByte red = scanline[x * 4 + 0];
                scanline[x * 4 + 0] = scanline[x * 4 + 2];
                scanline[x * 4 + 2] = red;
            }
        }
    }

    if (image->MipMapCount <= 1 && bytesPerPixel != 1)
        levelsNeeded = 1;
    else
        levelsNeeded = GTL::gmax(1u, levelsNeeded - 1);

    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    d3dTexture = driver->CreateTexture2D(texWidth, texHeight, levelsNeeded, 1, textureFormat, 1);

    if ((bytesPerPixel == 1) && (levelsNeeded > 1) && !resampleImage)
    {
        resampleImage = *GImage::Create(image->Format, image->Width, image->Height);
        memcpy(resampleImage->pData, image->pData, image->Height * image->Pitch);
    }

    UInt level;
    Graphics::Rect sourceRect = {0, 0, static_cast<int>(texWidth), static_cast<int>(texHeight)};
    Graphics::LockedRect locked;

    for (level = 0; level < levelsNeeded; level++)
    {
        static_cast<Graphics::Texture2D *>(d3dTexture)->LockLevel(level, &sourceRect, &locked, 0);

        UInt pitch = sourceImage->GetPitch();
        const UByte *mipData = sourceImage->GetMipLevelData(0, 0, 0, 0);
        UInt rows = sourceRect.height;
        for (UInt y = 0; y < rows; y++)
        {
            memcpy(static_cast<UByte *>(locked.bits) + y * locked.pitch, mipData + y * pitch, pitch);
        }

        if (level < (levelsNeeded - 1))
        {
            if (sourceImage == image)
            {
                resampleImage = new GImage(*image);
                sourceImage = resampleImage.GetPtr();
            }
            MipDownsample2xA8(&sourceRect.width, &sourceRect.height, sourceImage->pData);
        }
        static_cast<Graphics::Texture2D *>(d3dTexture)->UnlockLevel(level);
    }

    CallOnChange(0);
    return true;
}

// FUNCTION: 0x00A28190
bool Renderer::GTextureD3D9Impl::InitTexture(int sourceWidth, int sourceHeight, GImage::ImageFormat format, int mipmaps,
                                             int targetWidth, int targetHeight)
{
    if (renderer == 0)
        return false;
    if (d3dTexture != 0)
    {
        ReleaseTexture();
        height = 0;
        width = 0;
    }

    int formatIndex;
    if (format == GImage::Image_ARGB_8888)
        formatIndex = format + 2;
    else if (format == GImage::Image_RGB_888)
        formatIndex = format + 1;
    else
    {
        if (format != GImage::Image_A_8)
            return false;
        formatIndex = format - 4;
    }

    if (targetWidth == 0)
        targetWidth = sourceWidth;
    width = targetWidth;
    if (targetHeight == 0)
        targetHeight = sourceHeight;
    height = targetHeight;

    D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *driver = manager->GetCurrentDriver();
    Graphics::Texture2D *texture = driver->CreateTexture2D(width, height, mipmaps + 1, 1, formatIndex, 1);
    d3dTexture = texture;
    if (texture == 0)
    {
        height = 0;
        width = 0;
        return false;
    }
    return true;
}

// FUNCTION: 0x00A28240
bool Renderer::GTextureD3D9Impl::InitTextureFromFile(const char *filename, int targetWidth, int targetHeight)
{
    if (renderer == 0)
        return false;
    float *data = static_cast<float *>(GetUserData());
    if (data != 0)
    {
        uvLeft = data[7];
        uvTop = data[8];
        uvRight = data[9];
        uvBottom = data[10];
        SetUserData(0);
    }
    if (d3dTexture != 0)
    {
        ReleaseTexture();
        height = 0;
        width = 0;
    }
    if (filename == 0)
    {
        CallOnChange(0);
        return true;
    }
    resource = reinterpret_cast<const Multithreading::SynchSafePointer<void> &>(
        TexManager::TextureManager::Get()->Load(ECBase::ECString(filename), 1, 0));
    if (resource.IsValid())
    {
        if (static_cast<TextureAttribute *>(resource.Get())->Get() != 0)
        {
            Graphics::TextureInternal *texture =
                static_cast<Graphics::TextureInternal *>(static_cast<TextureAttribute *>(resource.Get())->Get());
            d3dTexture = texture;
            width = targetWidth;
            height = targetHeight;
            if (targetWidth == 0 || targetHeight == 0)
            {
                width = texture->GetWidth();
                height = static_cast<Graphics::TextureInternal *>(d3dTexture)->GetHeight();
            }
            CallOnChange(0);
            return true;
        }
    }
    height = 0;
    width = 0;
    return false;
}

// FUNCTION: 0x00A283B0
Renderer::GTextureD3D9Impl::~GTextureD3D9Impl()
{
    ReleaseTexture();
}

GRenderer *Renderer::GTextureD3D9Impl::GetRenderer() const
{
    return static_cast<GRenderer *>(renderer);
}
