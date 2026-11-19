// Candidate for 0x0050F8F0 Graphics::MaterialTextureParam::SetValue. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
    unsigned int GetDword_0x0();
};

namespace Graphics {
class MaterialTextureParam {
public:
    int pad0[9];
    unsigned int unk24;
    void SetValue(void* texture, unsigned int bytes, void* pass);
};
}

// FUNCTION: 0x0050F8F0
void Graphics::MaterialTextureParam::SetValue(void* texture, unsigned int bytes, void* pass)
{
    unk24 = ((Stub*)texture)->GetDword_0x0();
}
