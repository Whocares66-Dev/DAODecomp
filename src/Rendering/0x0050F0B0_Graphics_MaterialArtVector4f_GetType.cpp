// Candidate for 0x0050F0B0 Graphics::MaterialArtVector4f::GetType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialArtVector4f {
public:
    int GetType();
    int pad0[4];
    unsigned int unk10;
};
}

// FUNCTION: 0x0050F0B0
int Graphics::MaterialArtVector4f::GetType()
{
    return (1 < unk10) + 2;
}
