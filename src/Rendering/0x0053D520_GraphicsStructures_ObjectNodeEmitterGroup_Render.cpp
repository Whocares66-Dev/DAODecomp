#include "ECBase/ECDynArray.h"

namespace Graphics {
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    virtual void vf4();
    virtual void vf8();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(void* context);
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter;

class ObjectNodeEmitterGroup {
public:
    void Render(void* context);
    char pad0[0xc0];
    ECBase::ECDynArray<ObjectNodeEmitter*> emitterList;
};
}

// FUNCTION: 0x0053D520
void GraphicsStructures::ObjectNodeEmitterGroup::Render(void* context)
{
    unsigned count = emitterList.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeEmitter* e = emitterList[i];
        ((Graphics::IRenderableNode*)((char*)e + 0x180))->vf14(context);
    }
}
