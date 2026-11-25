#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderableNode.h"
#include "MaterialObjectRef.h"  // verified class header (tools/adopt.py)

// the address library's name for the null pointer returned past the end (0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }

// the element, else the null default: inline (ECDynArray::At's body with the scene vectors' shared default)
static __forceinline Graphics::IRenderableNode** NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize())
        return &nodes.CheckedAt(i);
    return &PtrVector_AtOrDefault::s_default;
}

class DwordSource {
public:
    virtual void vf0();
    virtual void vf4();
    virtual ECBase::ECString* GetString();
};

// FUNCTION: 0x0054CCA0
ECBase::ECDynArray<unsigned int> GraphicsStructures::Object::FindMaterialInstancesByName(void* name)
{
    ECBase::ECDynArray<unsigned int> result;
    int count = renderableNodes.InlineSize();
    for (int i = 0; i < count; ++i) {
        Graphics::IRenderableNode** node = NodeAt(renderableNodes, i);
        unsigned int inst = (unsigned int)(*node)->GetMaterialInstance();
        if (inst != 0) {
            // The verified declaration is void, but this caller consumes the ABI return register.
            typedef void* (MaterialObjectRef::*ShaderPointerGetter)();
            void* sp = (((MaterialObjectRef*)inst)->*reinterpret_cast<ShaderPointerGetter>(&MaterialObjectRef::GetShaderPointer))();
            DwordSource* d = (DwordSource*)((Stub*)sp)->GetDword_0x0();
            ECBase::ECString* s = d->GetString();
            if (s->EqualsNoCase((ECBase::ECString*)name) == true) {
                result.push_back(inst);
            }
        }
    }
    return result;
}
