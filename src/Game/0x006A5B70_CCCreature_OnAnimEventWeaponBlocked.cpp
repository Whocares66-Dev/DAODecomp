// Candidate for 0x006A5B70 CCCreature::OnAnimEventWeaponBlocked.

#include "CCCreature.h"
#include "LoadVFXTask.h"
#include "Stub.h"

namespace Lod {
unsigned char __cdecl IsModelLevelAtMost2(void* object);  // 0x007C4990 (no header yet)
}

// VfxManager::Place's parameter block (no header yet; its destructor is 0x007E9840, unnamed upstream)
class FxParams {
public:
    int type;
    unsigned int objectId;
    float scale;
    int zero;
    FxParams() { zero = 0; scale = 1.0f; }
    ~FxParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

// FUNCTION: 0x006A5B70
bool CCCreature::OnAnimEventWeaponBlocked(void* event)
{
    if (Lod::IsModelLevelAtMost2(this) != 0)
    {
        FxParams buf;
        buf.type = 8;
        buf.objectId = CGameObject_data.Get();
        VfxManager::Get()->Place(&buf, -1, 0, 0, 0, 0);
    }
    return true;
}