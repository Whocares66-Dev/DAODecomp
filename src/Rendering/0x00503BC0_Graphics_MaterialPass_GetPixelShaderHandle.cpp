// Candidate for 0x00503BC0 Graphics::MaterialPass::GetPixelShaderHandle. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
    Stub* GetDword_0x0();
    void* GetDword_0x34();
};

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x44];
    Stub stub44;
    void* GetPixelShaderHandle();
};
}

// FUNCTION: 0x00503BC0
void* Graphics::MaterialPass::GetPixelShaderHandle()
{
    return stub44.GetDword_0x0()->GetDword_0x34();
}
