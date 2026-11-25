// Candidate for 0x00A28190 Renderer::GTextureD3D9Impl::InitDynamicTexture. Check: python tools/daocheck.py <this file>

#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace Renderer {
class GTextureD3D9Impl {
public:
    int pad0[7];
    int field_0x1C;
    int field_0x20;
    int field_0x24;
    int pad28[(0x40 - 0x28) / 4];
    void* field_0x40;
    void ReleaseTexture();
    bool InitDynamicTexture(int width, int height, int format, int mipmaps, int targetWidth, int targetHeight);
};
}

// FUNCTION: 0x00A28190
bool Renderer::GTextureD3D9Impl::InitDynamicTexture(int width, int height, int format, int mipmaps, int targetWidth, int targetHeight)
{
    if (field_0x1C == 0)
        return false;
    if (field_0x40 != 0) {
        ReleaseTexture();
        field_0x24 = 0;
        field_0x20 = 0;
    }
    int uVar3;
    if (format == 1)
        uVar3 = format + 2;
    else if (format == 2)
        uVar3 = format + 1;
    else {
        if (format != 9)
            return false;
        uVar3 = format - 4;
    }
    if (targetWidth == 0)
        targetWidth = width;
    field_0x20 = targetWidth;
    if (targetHeight == 0)
        targetHeight = height;
    field_0x24 = targetHeight;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
    void* tex = dev->CreateTexture2D(field_0x20, field_0x24, mipmaps + 1, 1, uVar3, 1);
    field_0x40 = tex;
    if (tex == 0) {
        field_0x24 = 0;
        field_0x20 = 0;
        return false;
    }
    return true;
}
