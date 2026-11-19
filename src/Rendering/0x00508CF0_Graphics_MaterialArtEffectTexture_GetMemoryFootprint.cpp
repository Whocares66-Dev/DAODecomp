// Candidate for 0x00508CF0 Graphics::MaterialArtEffectTexture::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialArtEffectTexture {
public:
    void GetMemoryFootprint(unsigned int *bytes, unsigned int *extra);
};
}

// FUNCTION: 0x00508CF0
void Graphics::MaterialArtEffectTexture::GetMemoryFootprint(unsigned int *bytes, unsigned int *extra)
{
    *bytes = 0x6c;
}
