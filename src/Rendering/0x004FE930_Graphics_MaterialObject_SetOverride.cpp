#include "ECBase/ECString.h"
// Candidate for 0x004FE930 Graphics::MaterialObject::SetOverride. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



namespace Graphics {
struct MaterialObject {
    int pad0[0x38 / 4];
    ECBase::ECString overrideName;
    void SetOverride(const ECBase::ECString& name);
};
}

// FUNCTION: 0x004FE930
void Graphics::MaterialObject::SetOverride(const ECBase::ECString& name)
{
    overrideName = name;
}
