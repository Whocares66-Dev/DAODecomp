// Candidate for 0x00875230 D3DDriver::D3DTextureVolume::HasDeviceTexture. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct IDirect3DVolumeTexture9;

namespace D3DDriver {
class D3DTextureVolume {
public:
    bool HasDeviceTexture();
private:
    int pad0[0x12];
public:
    IDirect3DVolumeTexture9* d3dTexture;
};
}

// FUNCTION: 0x00875230
bool D3DDriver::D3DTextureVolume::HasDeviceTexture()
{
    return this->d3dTexture ? true : false;
}
