#include "Graphics/MaterialVertexShader.h"  // verified class header (tools/adopt.py)
struct Stub {
    unsigned int value;
    void* GetDword_0x0();
};

namespace Graphics {


class MaterialPixelShader {
public:
    void ApplyParameters(void* visitor);
};

class MaterialPass {
public:
    char pad0[0x3c];
    Stub field3C;
    char pad3D[4];
    Stub field44;
    char pad45[4];
    unsigned int unk4C;
    unsigned int unk50;
    void VisitShaders(void* visitor);
};
}

// FUNCTION: 0x00503B70
void Graphics::MaterialPass::VisitShaders(void* visitor)
{
    if (field3C.value != 0) {
        ((MaterialVertexShader*)field3C.GetDword_0x0())->ApplyParameters(visitor);
    }
    if (field44.value != 0) {
        ((MaterialPixelShader*)field44.GetDword_0x0())->ApplyParameters(visitor);
    }
}
