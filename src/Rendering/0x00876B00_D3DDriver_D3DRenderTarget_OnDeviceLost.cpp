#include "D3DDriver/D3DTexture2D.h"

namespace D3DDriver {

class D3DRenderTarget {
public:
    void OnDeviceLost(int unused);
    int pad0[2];
    bool lost;                  // +0x8
    bool registered;            // +0x9
    unsigned short unkA;        // +0xA
    int unkC;                   // +0xC
    int unk10;                  // +0x10
    int unk14;                  // +0x14
    D3DTexture2D* texture;      // +0x18
    unsigned char unk1C;        // +0x1C
    bool isBackBuffer;          // +0x1D
    IDirect3DSurface9* colorSurface;  // +0x20
    IDirect3DSurface9* depthSurface;  // +0x24
};

}

// FUNCTION: 0x00876B00
void D3DDriver::D3DRenderTarget::OnDeviceLost(int unused)
{
    lost = true;
    if (colorSurface != 0) {
        colorSurface->Release();
        colorSurface = 0;
    }
    if (depthSurface != 0) {
        depthSurface->Release();
        depthSurface = 0;
    }
    if (!isBackBuffer && texture != 0) {
        texture->OnDeviceLost(unused);
    }
}

