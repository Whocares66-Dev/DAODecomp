// Candidate for 0x00503BB0 Graphics::MaterialPass::GetVertexShaderHandle. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Stub {
class Object {
public:
    Object* GetDword_0x0();
    void* GetDword_0x34();
};
}

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x3C];
    Stub::Object shader;
    void* GetVertexShaderHandle();
};
}

// FUNCTION: 0x00503BB0
void* Graphics::MaterialPass::GetVertexShaderHandle()
{
    return shader.GetDword_0x0()->GetDword_0x34();
}
