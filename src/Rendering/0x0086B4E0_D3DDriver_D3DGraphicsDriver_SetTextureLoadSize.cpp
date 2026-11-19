// Candidate for 0x0086B4E0 D3DDriver::D3DGraphicsDriver::SetTextureLoadSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x7360 / 4];
    int textureLoadWidth;
    int textureLoadHeight;
    void SetTextureLoadSize(int width, int height);
};
}

// FUNCTION: 0x0086B4E0
void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    textureLoadWidth = width;
    textureLoadHeight = height;
}
