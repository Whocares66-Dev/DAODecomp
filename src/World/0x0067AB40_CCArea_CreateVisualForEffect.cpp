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

class CCArea : public CGameObject {
public:
    int CreateVisualForEffect(void* effect);
};

// FUNCTION: 0x0067AB40
int CCArea::CreateVisualForEffect(void* effect)
{
    ScopedVisualEffectParams p;
    CGameEffect* obj = (CGameEffect*)effect;
    ((CGameEffect*)this)->GetVisualParams(obj, &p, (int*)&effect);
    int h = obj->vfxHandle;
    return ((int (__thiscall *)(CCArea*, void*, int, int, int, int))(*(void***)this)[16])(this, &p, h, (int)effect, (int)obj->GetVector(0), (int)obj->GetVector(1));
}
