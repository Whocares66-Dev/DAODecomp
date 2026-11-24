// Candidate for 0x00503980 Graphics::MaterialPass::SetVertexShaderName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ECBase/ECString.h"

namespace Graphics {
class MaterialPass {
public:
    int unk0;
    ECBase::ECString vertexShaderName;
    ECBase::ECString& SetVertexShaderName(const ECBase::ECString& name);
};
}

// FUNCTION: 0x00503980
ECBase::ECString& Graphics::MaterialPass::SetVertexShaderName(const ECBase::ECString& name)
{
    return vertexShaderName = name;
}
