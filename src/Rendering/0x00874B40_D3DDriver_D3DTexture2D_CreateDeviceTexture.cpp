#include "D3DDriver/D3DTexture2D.h"

// FUNCTION: 0x00874B40
void D3DDriver::D3DTexture2D::CreateDeviceTexture(IDirect3DDevice9* device, int w, int h)
{
    if (deviceTexture == 0) {
        width = w;
        height = h;
        int (__stdcall *fn)(IDirect3DDevice9*, int, int, unsigned, unsigned, unsigned, unsigned, IDirect3DTexture9**, void**);
        fn = (int (__stdcall *)(IDirect3DDevice9*, int, int, unsigned, unsigned, unsigned, unsigned, IDirect3DTexture9**, void**))(*(void***)device)[23];
        fn(device, w, h, levels, usage, format, 0, (IDirect3DTexture9**)&w, 0);
        deviceTexture = (IDirect3DTexture9*)w;
    }
}
