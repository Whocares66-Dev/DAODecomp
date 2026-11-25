#include "CCArea.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "VisualEffectParams.h"  // verified class header (tools/adopt.py)
struct Vector3;

#include "Stub.h"

struct ScopedVisualEffectParams : VisualEffectParams {
    ScopedVisualEffectParams() { f0 = 0; owner = -1; scale = 1.0f; tint = 0; }
    ~ScopedVisualEffectParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

#include "CGameEffect.h"


// FUNCTION: 0x0067AB40
int CCArea::CreateVisualForEffect(void* effect)
{
    ScopedVisualEffectParams p;
    CGameEffect* obj = (CGameEffect*)effect;
    // 0x0079F540 is called with this override's own this (the SEffectsHolder base at +0xCC): the library files it under
    // CGameObject, as CCObject::CreateVisualForEffect 0x00695E70 calls it.
    reinterpret_cast<CGameObject*>((char*)this + 0xCC)->GetVisualParams(obj, &p, (int*)&effect);
    int h = obj->vfxHandle;
    return CreateVisual((int)&p, h, (int)effect, (int)obj->GetVector(0), (int)obj->GetVector(1));
}
