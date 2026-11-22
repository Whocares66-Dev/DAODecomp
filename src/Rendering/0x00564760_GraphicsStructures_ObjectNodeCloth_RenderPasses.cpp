namespace Graphics { class MaterialParameterBlock; }

// ObjectNode.h omits the nonvirtual method defined in 0x004F4AC0.
// Add its declaration immediately after the material instance destructor.
#define MaterialObjectInstance() MaterialObjectInstance(); \
    bool RenderPasses(void*, void*, void*, MaterialParameterBlock*, unsigned)
#include "GraphicsStructures/ObjectNode.h"
#undef MaterialObjectInstance

namespace GraphicsStructures {
class ObjectNodeCloth {
public:
    void RenderPasses(void* context, Graphics::MaterialParameterBlock* pass, unsigned index);
    void UploadSimulationResults();
};
}

// FUNCTION: 0x00564760
void GraphicsStructures::ObjectNodeCloth::RenderPasses(void* context, Graphics::MaterialParameterBlock* pass, unsigned index)
{
    char* base = reinterpret_cast<char*>(this);
    if (base[0x2c4] != 0) {
        reinterpret_cast<ObjectNodeCloth*>(base - 0x180)->UploadSimulationResults();
    }
    if (base[0x2c5] != 0) {
        ObjectNode* node = reinterpret_cast<ObjectNode*>(base - 0x180);
        (*reinterpret_cast<Graphics::MaterialObjectInstance**>(base - 0x30))->RenderPasses(node->GetDrawBatch(), context,
            *reinterpret_cast<void**>(base - 0x28), pass, index);
    }
}
