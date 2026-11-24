// Candidate for 0x006978C0 CCObject::RemoveVisualEffects. Check: python tools/daocheck.py <this file>

#include "SmartData/Attribute.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    int pad4[0x54 / 4];
};
}

class VfxManager {
public:
    static VfxManager* Get();
    void RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully);
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    void RemoveVisualEffects();
};

// FUNCTION: 0x006978C0
void CCObject::RemoveVisualEffects()
{
    StopAllEffectVisuals();
    unsigned int objectId = CGameObject_data.Get();
    bool stop = false;
    VfxManager::Get()->RemoveEffectsOfObject(objectId, stop);
}
