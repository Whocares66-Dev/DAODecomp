#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    char pad0[0x23c];
    bool unk23C;
    bool GetShownInRoom();
};

struct EffectMatcher {
    int pad0[10];
    int unk28;
    static bool __stdcall DurationTypeIs(EffectMatcher* self, int type);
};

class AnimBase;

class AnimBase {
public:
    int pad0[0xE4 / 4];
    int rootMotionEndTime;  // 0xE4
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // SEffectsHolder subobject at 0x070
    void SetRootMotionEndTime(int value);
};

// From src/Game/0x006951C0_CCObject_GetShownInRoom.cpp
// FUNCTION: 0x006951C0
bool CCObject::GetShownInRoom()
{
    return unk23C;
}

// From src/Game/0x00695400_EffectMatcher_DurationTypeIs.cpp
// FUNCTION: 0x00695400
bool __stdcall EffectMatcher::DurationTypeIs(EffectMatcher* self, int type) {
    return self->unk28 == type;
}

// From src/Game/0x00695780_CCCreature_SetRootMotionEndTime.cpp
// FUNCTION: 0x00695780
void CCCreature::SetRootMotionEndTime(int value)
{
    AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(effects)->GetAnimation());
    if (anim != 0)
    {
        anim->rootMotionEndTime = value;
    }
}
