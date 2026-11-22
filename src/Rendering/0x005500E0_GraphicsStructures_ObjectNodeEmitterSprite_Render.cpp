// Supply the missing member declaration locally, preserving the emitter layout.
#define emitterBlueprint emitterBlueprint; void SubmitSplats(void* drawContext)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#undef emitterBlueprint

namespace GraphicsStructures {

class RenderIface {
public:
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {}
    virtual unsigned GetFlags() { return 0; }
};

class RenderOwner {
public:
    char pad0[8];
    RenderIface iface;
};

class ObjectNodeEmitterSprite {
public:
    void Render(void* ctx);
};

}

// FUNCTION: 0x005500E0
void GraphicsStructures::ObjectNodeEmitterSprite::Render(void* ctx)
{
    RenderOwner* ob = *(RenderOwner**)((char*)this - 0x2c);
    unsigned flags = ob->iface.GetFlags();
    if (flags & 0x20) {
        ObjectNodeEmitter* em = (ObjectNodeEmitter*)((char*)this - 0x180);
        em->SubmitSplats(ctx);
        float zero = 0.0f;
        if (!(*(float*)((char*)this + 0x360) <= zero)) {
            unsigned n = ((unsigned (__thiscall*)(void*))(*(void***)em)[39])(em);
            if (n > 0 && *((char*)this + 0x38c) == 1) {
                void** o = *(void***)((char*)this - 0x30);
                *((char*)this + 0x38c) = 0;
                void** vt = *(void***)o;
                ((void (__thiscall*)(void*, void*, void*, int))vt[2])(*(void**)((char*)this - 0x30), em->GetDrawBatch(), ctx, 1);
            }
        }
    }
}
