// Candidate for 0x0050B4C0 Graphics::MaterialInternalParamTemp::Build. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialInternalParamTemp {
public:
    int pad0[0x18];              // 0x00..0x5F
    int unk60;                   // 0x60
    int CreateParam();
    void Build();
};
}

// FUNCTION: 0x0050B4C0
void Graphics::MaterialInternalParamTemp::Build()
{
    unk60 = CreateParam();
}
