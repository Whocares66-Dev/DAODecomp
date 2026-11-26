#include "CCObject.h"
#include "SmartData/Attribute.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class AnimBase {
public:
    int pad0[0x2F];
    int rootMotionClipTimeMs;
};

namespace SmartData {
}

class VfxManager {
public:
    static VfxManager* Get();
    void RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully);
};

// From src/Game/0x00695690_CCObject_GetAnimBaseField_0xBC.cpp
// FUNCTION: 0x00695690
int CCObject::GetAnimBaseField_0xBC()
{
    if (animBase != 0) {
        return animBase->rootMotionClipTimeMs;
    }
    return 0;
}

// From src/Game/0x006978C0_CCObject_RemoveVisualEffects.cpp
// FUNCTION: 0x006978C0
void CCObject::RemoveVisualEffects()
{
    StopAllEffectVisuals();
    unsigned int objectId = CGameObject_data.Get();
    bool stop = false;
    VfxManager::Get()->RemoveEffectsOfObject(objectId, stop);
}
