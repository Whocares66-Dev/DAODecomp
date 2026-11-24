#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "VisualEffectParams.h"  // verified class header (tools/adopt.py)
struct Vector3;

#include "Stub.h"

struct ScopedVisualEffectParams : VisualEffectParams {
    ScopedVisualEffectParams() { f0 = 0; owner = -1; scale = 1.0f; tint = 0; }
    ~ScopedVisualEffectParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

class CDataArrays {
public:
    char pad0[0x74];
    int unk74;
    Vector3* GetVector(unsigned int index);
};

class CGameEffect {
public:
    void GetVisualParams(void* effect, VisualEffectParams* p, void** out);
};

class CCArea : public CGameObject {
public:
    int CreateVisualForEffect(void* effect);
};

// FUNCTION: 0x0067AB40
int CCArea::CreateVisualForEffect(void* effect)
{
    ScopedVisualEffectParams p;
    void* obj = effect;
    ((CGameEffect*)this)->GetVisualParams(obj, &p, &effect);
    int h = ((CDataArrays*)obj)->unk74;
    return ((int (__thiscall *)(CCArea*, void*, int, int, int, int))(*(void***)this)[16])(this, &p, h, (int)effect, (int)((CDataArrays*)obj)->GetVector(0), (int)((CDataArrays*)obj)->GetVector(1));
}
