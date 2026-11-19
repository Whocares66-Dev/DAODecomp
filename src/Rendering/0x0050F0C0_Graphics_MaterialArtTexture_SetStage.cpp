// Candidate for 0x0050F0C0 Graphics::MaterialArtTexture::SetStage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialArtTexture {
public:
    int pad0[4];
    unsigned short stage;
    void SetStage(unsigned short stage);
};
}

// FUNCTION: 0x0050F0C0
void Graphics::MaterialArtTexture::SetStage(unsigned short stage)
{
    this->stage = stage;
}
