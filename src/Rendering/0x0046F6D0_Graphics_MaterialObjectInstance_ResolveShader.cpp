#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
namespace Graphics {

class MaterialObjectInstance {
public:
 int pad0[3]; MaterialSemantic* semantic;
 int pad10[11]; MaterialSemantic* sem3c;
 int unk40; MaterialObjectInstance* inst44;
 void* ResolveShader();
};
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
 if (p->sem3c) return (void*)p->sem3c->GetTechnique();
 return (void*)p->semantic->GetTechnique();
}
