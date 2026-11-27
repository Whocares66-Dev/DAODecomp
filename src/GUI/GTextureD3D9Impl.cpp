#include "Renderer/GTextureD3D9Impl.h"

#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/TextureInternal.h"

// FUNCTION: 0x00A27950
int Renderer::GTextureD3D9Impl::GetFormat()
{
    if (d3dTexture != 0)
        return static_cast<Graphics::TextureInternal*>(d3dTexture)->vf2C();
    return -1;
}

// FUNCTION: 0x00A27C00
void Renderer::GTextureD3D9Impl::ReleaseTexture()
{
    if (d3dTexture != 0) {
        if (resource.target != 0) {
            resource = static_cast<void*>(0);
            d3dTexture = 0;
            return;
        }
        Graphics::GraphicsDriver* driver = Graphics::GetSubmitDriver();
        driver->DestroyTexture(d3dTexture);
        d3dTexture = 0;
    }
}

// FUNCTION: 0x00A28190
bool Renderer::GTextureD3D9Impl::InitTexture(int sourceWidth, int sourceHeight, GImage::ImageFormat format,
                                            int mipmaps, int targetWidth, int targetHeight)
{
    if (renderer == 0)
        return false;
    if (d3dTexture != 0) {
        ReleaseTexture();
        height = 0;
        width = 0;
    }

    int formatIndex;
    if (format == GImage::Image_ARGB_8888)
        formatIndex = format + 2;
    else if (format == GImage::Image_RGB_888)
        formatIndex = format + 1;
    else {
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

    D3DDriver::D3DGraphicsDriverManager* manager = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver* driver = manager->GetCurrentDriver();
    Graphics::Texture2D* texture = driver->CreateTexture2D(width, height, mipmaps + 1, 1, formatIndex, 1);
    d3dTexture = texture;
    if (texture == 0) {
        height = 0;
        width = 0;
        return false;
    }
    return true;
}

