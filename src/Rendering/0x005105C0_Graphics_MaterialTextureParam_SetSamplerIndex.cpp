// Candidate for 0x005105C0 Graphics::MaterialTextureParam::SetSamplerIndex. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialTextureParam {
public:
    int pad0[10];
    unsigned short unk28;
    void SetSamplerIndex(unsigned short index);
};
}

// FUNCTION: 0x005105C0
void Graphics::MaterialTextureParam::SetSamplerIndex(unsigned short index)
{
    unk28 = index;
}
