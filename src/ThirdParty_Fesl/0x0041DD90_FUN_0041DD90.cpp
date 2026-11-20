namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0;
    int textureLoadWidth;
    int pad1;
    int textureLoadHeight;
    void SetTextureLoadSize(int width, int height);
};
}

// FUNCTION: 0x0041DD90
void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    textureLoadWidth = height;
    textureLoadHeight = width;
}
