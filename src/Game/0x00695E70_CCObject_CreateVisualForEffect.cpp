#include "CCObject.h"
#include "VisualEffectParams.h"  // verified class header (tools/adopt.py)
#include "Stub.h"
#include "CGameEffect.h"
#include "CGameObject.h"

// Retain the original local initialization and scoped cleanup.
class ScopedVisualEffectParams : public VisualEffectParams {
public:
    ScopedVisualEffectParams() { f0 = 0; owner = -1; scale = 1.0f; tint = 0; }
    ~ScopedVisualEffectParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

// FUNCTION: 0x00695E70
int CCObject::CreateVisualForEffect(void* effect)
{
    ScopedVisualEffectParams p;
    CGameEffect* e = (CGameEffect*)effect;
    int out;
    // GetVisualParams does not use its this; the exe passes the SEffectsHolder (+0x70) pointer it was called with, with no null test
    reinterpret_cast<CGameObject*>(reinterpret_cast<char*>(this) + 0x70)->GetVisualParams(e, &p, &out);
    int h = e->vfxHandle;
    return CreateVisual((int)&p, h, out, 0, 0);
}
