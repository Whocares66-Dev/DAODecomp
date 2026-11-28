#include "Renderer/GTextureD3D9Impl.h"

#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"
#include "Graphics/TextureInternal.h"
#include <string.h>

#include "Renderer/ScaleformRenderer.h"
#include "SmartData/Attribute.h"
#include "TexManager/TextureManager.h"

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

// FUNCTION: 0x00A27950
int Renderer::GTextureD3D9Impl::GetFormat()
{
    if (d3dTexture != 0)
        return static_cast<Graphics::TextureInternal *>(d3dTexture)->vf2C();
    return -1;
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

// FUNCTION: 0x00A283B0
Renderer::GTextureD3D9Impl::~GTextureD3D9Impl()
{
    ReleaseTexture();
}
