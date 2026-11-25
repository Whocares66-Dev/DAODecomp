#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialObjectInstance.h"

namespace Graphics {
__forceinline bool AdvanceShaderInstance(MaterialObjectInstance*& p) {
 MaterialObjectInstance* n = p->inst44;
 if (!n) return false;
 p = n;
 return true;
}
}
// FUNCTION: 0x0046F6D0
void* Graphics::MaterialObjectInstance::ResolveShader()
{
 MaterialObjectInstance* p = this;
 while (AdvanceShaderInstance(p)) {}
 if (p->semanticOverride.first) return (void*)p->semanticOverride.first->GetTechnique();
 return (void*)p->semantic->GetTechnique();
}
