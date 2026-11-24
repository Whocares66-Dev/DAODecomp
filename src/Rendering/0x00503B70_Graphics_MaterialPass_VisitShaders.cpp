#include "Graphics/MaterialVertexShader.h"
#include "Graphics/MaterialPixelShader.h"

namespace Graphics {

// MaterialPass's shader pointers (Graphics/MaterialTechnique.h doesn't declare its fields yet)
class MaterialPass {
public:
    char pad0[0x3c];
    Multithreading::SynchSafePointer<MaterialVertexShader> vertexShader;  // +0x3C
    Multithreading::SynchSafePointer<MaterialPixelShader> pixelShader;    // +0x44
    unsigned int unk4C;
    unsigned int unk50;
    void VisitShaders(void* visitor);
};
}

// FUNCTION: 0x00503B70
void Graphics::MaterialPass::VisitShaders(void* visitor)
{
    if (vertexShader.target != 0) {
        vertexShader.Get()->ApplyParameters(visitor);
    }
    if (pixelShader.target != 0) {
        pixelShader.Get()->ApplyParameters(visitor);
    }
}
