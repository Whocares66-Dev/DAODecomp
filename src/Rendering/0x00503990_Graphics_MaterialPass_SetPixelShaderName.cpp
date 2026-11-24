// Candidate for 0x00503990 Graphics::MaterialPass::SetPixelShaderName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ECBase/ECString.h"

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x20];
    ECBase::ECString pixelShaderName;
    ECBase::ECString& SetPixelShaderName(const ECBase::ECString& name);
};
}

// FUNCTION: 0x00503990
ECBase::ECString& Graphics::MaterialPass::SetPixelShaderName(const ECBase::ECString& name) {
    return pixelShaderName = name;
}
