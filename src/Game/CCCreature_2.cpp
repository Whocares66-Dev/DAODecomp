#include <xmmintrin.h>
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include <stdlib.h>
#include "CClientExoApp.h"
#include "SmartData/Attribute.h"
#include "SEffectsHolder.h"

class AnimBase {
public:
    int pad0[0xD0 / 4];
    __m128 rootMotionTargetPosition;  // 0xD0
    int unkE0;                        // 0xE0
    int unkE4;                        // 0xE4
    unsigned char easePositionFlag;   // 0xE8
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects;            // 0x070: SEffectsHolder subobject vptr
    void SetRootMotionTargetPosition(__m128* pos);
};

// Declare the static helper defined in 0x0079F410 without changing the header's layout.

// From src/Game/0x00695720_CCCreature_SetRootMotionTargetPosition.cpp
// FUNCTION: 0x00695720
void CCCreature::SetRootMotionTargetPosition(__m128* pos)
{
    AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(&effects)->GetAnimation());
    if (anim != 0)
    {
        anim->rootMotionTargetPosition = *pos;
        anim->easePositionFlag = 1;
    }
}

// From src/Game/0x006A01E0_CCCreature_PickPauseTwitchAnimation.cpp
// FUNCTION: 0x006A01E0
int __cdecl PickPauseTwitchAnimation(void)
{
    int result = 0;
    int mode = g_clientExoApp->GetGameMode();
    if (mode >= 0 && (mode <= 1 || mode == 3))
    {
        result = rand() % 5 + 0x280;
    }
    return result;
}

// From src/Game/0x006A6690_CCCreature_ApplyGhostVfxToItem.cpp
// FUNCTION: 0x006A6690
void __cdecl ApplyGhostVfxToItem(void* item)
{
    CGameEffect* effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = 4;
        effect->SetInteger(0, 0xbbf);
        *(int*)((char*)effect + 0x44) = 0x249f4; // abilityId
        int creatorId = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)item + 4))->Get();
        CGameEffect::SetCreatorFromObjectId(effect, creatorId);
        ((SEffectsHolder*)((char*)item + 0x70))->AddEffect(effect);
    }
}
