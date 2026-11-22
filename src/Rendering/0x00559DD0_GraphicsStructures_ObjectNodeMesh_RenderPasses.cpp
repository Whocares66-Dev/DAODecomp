namespace Graphics { class MaterialParameterBlock; }

// Supply the nonvirtual member defined at 0x004F4AC0 alongside the destructor.
#define MaterialObjectInstance() MaterialObjectInstance(); \
    bool RenderPasses(void*, void*, void*, MaterialParameterBlock*, unsigned)
#include "GraphicsStructures/ObjectNode.h"
#undef MaterialObjectInstance
namespace GraphicsStructures {
class ObjectNodeMeshSub {
public:
    void RenderPasses(void* context, int a, int b);
};
}

// FUNCTION: 0x00559DD0
void GraphicsStructures::ObjectNodeMeshSub::RenderPasses(void* context, int a, int b)
{
    char* base = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<unsigned*>(base - 0x28) > 0) {
        ObjectNode* self = reinterpret_cast<ObjectNode*>(base - 0x180);
        *reinterpret_cast<ObjectNode**>(static_cast<char*>(context) + 0xe4) = self;
        (*reinterpret_cast<Graphics::MaterialObjectInstance**>(base - 0x30))->RenderPasses(
            self->GetDrawBatch(), context, *reinterpret_cast<void**>(base - 0x28),
            reinterpret_cast<Graphics::MaterialParameterBlock*>(a), b);
    }
}
