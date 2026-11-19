// Candidate for 0x00505ED0 Graphics::MaterialPass::Rebind. Check: python tools/daocheck.py <this file>

class Stub {
public:
    void* GetDword_0x0();
    unsigned int GetDword_0x34();
};

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x3c];
    Stub field3C;
    char pad3D[7];
    Stub field44;
    char pad45[7];
    unsigned int unk4C;
    unsigned int unk50;
    void ResolveParameters();
    void Rebind();
};
}

// FUNCTION: 0x00505ED0
void Graphics::MaterialPass::Rebind()
{
    Stub* p = (Stub*)field3C.GetDword_0x0();
    unk4C = p->GetDword_0x34();
    p = (Stub*)field44.GetDword_0x0();
    unk50 = p->GetDword_0x34();
    ResolveParameters();
}
