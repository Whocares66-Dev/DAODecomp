struct IDirect3DCubeTexture9;
struct IDirect3DDevice9;

typedef int (__stdcall *CreateCubeTextureFn)(IDirect3DDevice9* self, unsigned edgeLength, unsigned levels,
                                             unsigned usage, unsigned format, unsigned pool,
                                             IDirect3DCubeTexture9** ppCubeTexture, void** pSharedHandle);

namespace D3DDriver {
class D3DTextureCubeMap {
public:
    int pad0[2];
    unsigned levels;        // +0x08
    int pad1[12];           // +0x0C
    unsigned edgeLength;    // +0x3C
    IDirect3DCubeTexture9* deviceTexture; // +0x40
    unsigned usage;         // +0x44
    unsigned format;        // +0x48

    void CreateDeviceTexture(IDirect3DDevice9* device, int, int);
};
}

// FUNCTION: 0x00874B90
void D3DDriver::D3DTextureCubeMap::CreateDeviceTexture(IDirect3DDevice9* device, int, int)
{
    unsigned lv = levels;
    CreateCubeTextureFn fn = (CreateCubeTextureFn)(*(void***)device)[25];
    fn(device, edgeLength, lv, usage, format, 0, (IDirect3DCubeTexture9**)&device, 0);
    deviceTexture = (IDirect3DCubeTexture9*)device;
}
