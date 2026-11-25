#include "SmartData/Attribute.h"
#include "Stub.h"

class VfxManager {
public:
    static VfxManager* Get();
    int Place(void* a, int id, int b, int c, int d, int e);
};

class VfxParams {
public:
    int type;
    void* attr;
    float scale;
    int zero;
    VfxParams() : scale(1.0f), zero(0) {}
    ~VfxParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

class CCCreature {
public:
    int unk0;
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;   // 0x04
    bool CanBleed();
    bool OnAnimEventDecapitateVFX(void* event);
};

// FUNCTION: 0x006A5C10
bool CCCreature::OnAnimEventDecapitateVFX(void* event)
{
    if (CanBleed())
    {
        VfxParams p;
        p.type = 0x402;
        p.attr = attr4.Get();
        int r = VfxManager::Get()->Place(&p, -1, 0, 0, 0, 0);
        return r != -1;
    }
    return true;
}
