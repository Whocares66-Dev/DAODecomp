#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace RenderPassSupport {
// The verified header omits this rendering entry point; no additional state.
class MaterialObjectInstance : public Graphics::MaterialObjectInstance {
public:
    void RenderPasses(void* batch, void* ctx, unsigned flag, unsigned a, unsigned b);
};
}

namespace GraphicsStructures {
class ObjectNodeWeaponBase {
public:
    int pad0[0x60];
};

class IRenderableNodeStandIn {
public:
    int pad0[16];
    char unk40;
    char unk41;
    char unk42;
    void RenderPasses(void* ctx, unsigned a, unsigned b);
};

class ObjectNodeWeapontrail : public ObjectNodeWeaponBase, public IRenderableNodeStandIn {
public:
    void UpdateTrail();
};
}

// FUNCTION: 0x005B0C70
void GraphicsStructures::IRenderableNodeStandIn::RenderPasses(void* ctx, unsigned a, unsigned b)
{
    if (unk40 != 0 || unk42 != 0) {
        char* base = (char*)this;
        ObjectNode* node = (ObjectNode*)(base - 0x180);
        ((RenderPassSupport::MaterialObjectInstance*)*(void**)(base - 0x30))->RenderPasses(node->GetDrawBatch(), ctx, 1, a, b);
    }
}
