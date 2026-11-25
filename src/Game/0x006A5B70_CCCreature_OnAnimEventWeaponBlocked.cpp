#include "SmartData/Attribute.h"
// Candidate for 0x006A5B70 CCCreature::OnAnimEventWeaponBlocked.



#include "Stub.h"

class VfxManager {
public:
    static VfxManager* Get();
    int Place(void* a, int id, int b, int c, int d, int e);
};

namespace Lod {
unsigned char __cdecl IsModelLevelAtMost2(void* object);
}

class FxParams {
public:
    int type;
    void* attr;
    float scale;
    int zero;
    FxParams() { zero = 0; scale = 1.0f; }
    ~FxParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;   // 0x004
    bool OnAnimEventWeaponBlocked(void* event);
};

// FUNCTION: 0x006A5B70
bool CCCreature::OnAnimEventWeaponBlocked(void* event)
{
    if (Lod::IsModelLevelAtMost2(this) != 0)
    {
        FxParams buf;
        buf.type = 8;
        buf.attr = attr.Get();
        VfxManager::Get()->Place(&buf, -1, 0, 0, 0, 0);
    }
    return true;
}
