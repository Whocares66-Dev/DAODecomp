// Candidate for 0x00874E50 D3DDriver::D3DTexture2D::HasDeviceTexture. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct IDirect3DTexture9;

namespace D3DDriver {
class D3DTexture2D {
public:
    int pad0[0x13];
    IDirect3DTexture9* deviceTexture;
    bool HasDeviceTexture() const;
};
}

// FUNCTION: 0x00874E50
bool D3DDriver::D3DTexture2D::HasDeviceTexture() const
{
    return deviceTexture ? true : false;
}
