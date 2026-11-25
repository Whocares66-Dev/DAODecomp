#include "CCCreature.h"
#include "LoadVFXTask.h"
#include "Stub.h"

// VfxManager::Place's parameter block (no header yet; its destructor is 0x007E9840, unnamed upstream)
class VfxParams {
public:
    int type;
    unsigned int objectId;
    float scale;
    int zero;
    VfxParams() : scale(1.0f), zero(0) {}
    ~VfxParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

// FUNCTION: 0x006A5C10
bool CCCreature::OnAnimEventDecapitateVFX(void* event)
{
    if (CanBleed())
    {
        VfxParams p;
        p.type = 0x402;
        p.objectId = CGameObject_data.Get();
        int r = VfxManager::Get()->Place(&p, -1, 0, 0, 0, 0);
        return r != -1;
    }
    return true;
}