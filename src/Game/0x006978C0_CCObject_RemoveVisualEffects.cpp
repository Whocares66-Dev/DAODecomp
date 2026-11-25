#include "CCObject.h"
// Candidate for 0x006978C0 CCObject::RemoveVisualEffects. Check: python tools/daocheck.py <this file>

#include "SmartData/Attribute.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
namespace SmartData {
}

class VfxManager {
public:
    static VfxManager* Get();
    void RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully);
};


// FUNCTION: 0x006978C0
void CCObject::RemoveVisualEffects()
{
    StopAllEffectVisuals();
    unsigned int objectId = CGameObject_data.Get();
    bool stop = false;
    VfxManager::Get()->RemoveEffectsOfObject(objectId, stop);
}
