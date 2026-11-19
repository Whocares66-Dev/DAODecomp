struct IDirect3DTexture9;
struct IDirect3DDevice9;

namespace D3DDriver {
class D3DTexture2D {
public:
    int pad0[2];
    unsigned levels;                  // +0x08
    int pad1[14];                     // +0x0C
    int width;                        // +0x44
    int height;                       // +0x48
    unsigned deviceTextureRaw;        // +0x4C (IDirect3DTexture9*)
    unsigned usage;                   // +0x50
    unsigned format;                  // +0x54

    void CreateDeviceTexture(IDirect3DDevice9* device, int w, int h);
};
}

// FUNCTION: 0x00874B40
void D3DDriver::D3DTexture2D::CreateDeviceTexture(IDirect3DDevice9* device, int w, int h)
{
    if (deviceTextureRaw == 0) {
        width = w;
        height = h;
        int (__stdcall *fn)(IDirect3DDevice9*, int, int, unsigned, unsigned, unsigned, unsigned, IDirect3DTexture9**, void**);
        fn = (int (__stdcall *)(IDirect3DDevice9*, int, int, unsigned, unsigned, unsigned, unsigned, IDirect3DTexture9**, void**))(*(void***)device)[23];
        fn(device, w, h, levels, usage, format, 0, (IDirect3DTexture9**)&w, 0);
        deviceTextureRaw = (unsigned)w;
    }
}
