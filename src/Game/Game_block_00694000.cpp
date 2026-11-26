#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CastRecord.h"  // verified class header (tools/adopt.py)

class TutorialSubobject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void SetEnabled(unsigned char enabled);
};

class TutorialControl {
public:
    TutorialControl(const TutorialControl& other);
    char pad0[0x74];
    TutorialSubobject sub;
    char pad1[0xa4 - 0x78];
    void* Clone();
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual bool OnAnimationEvent(void* event, bool skip);
    virtual void vfBC();
    virtual void vfC0();
    virtual void* GetObjectById(unsigned int objectId);
    virtual void vfC8();
    virtual bool OnAnimEventAnimationDone(void* eventRecord);
    virtual bool FadeOutFinishedAnimation(void* event);
    virtual bool OnAnimEventBlendStart(void* eventRecord);
    virtual void PlayImpactSound(int weaponMaterial, int eventId);
    virtual bool RaiseProjectileLaunched(void* eventRecord);
    virtual bool OnAnimEventDetonateEmitter(void* eventRecord);
    virtual bool OnAnimEventGameSpeed(void* eventRecord);
    virtual bool OnAnimEventVFXInstant(void* eventRecord);
    virtual void OnCommandStarted(int commandType);
    virtual void OnAnimEventProjectileLoad();
};

class EffectMatcher {
public:
    int pad0[18];
    int unk48;
    static bool __stdcall InvalidWordIs(EffectMatcher* self, int value);
};

class AnimBase {
public:
    int pad0[0xE0 / 4];
    float rootMotionTargetYaw;   // 0xE0
    int unkE4;                   // 0xE4
    unsigned char unkE8;         // 0xE8
    unsigned char easeYawFlag;   // 0xE9
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // 0x070, abstract interface storage
    void SetRootMotionTargetYaw(float yaw);
};

class CastRecordHolder {
public:
    int pad0[2];
    CastRecord* unk8;
    CastRecord* Get();
};

// From src/Game/0x00694180_TutorialControl_Clone.cpp
// FUNCTION: 0x00694180
void* TutorialControl::Clone()
{
    return new TutorialControl(*this);
}

// From src/Game/0x00694EE0_CCObject_OnAnimationEvent.cpp
// FUNCTION: 0x00694EE0
bool CCObject::OnAnimationEvent(void* event, bool skip)
{
    bool result = false;
    if (!skip) {
        switch (*(int*)event) {
        case 11:
            result = OnAnimEventBlendStart(event);
            break;
        case 13:
            result = OnAnimEventAnimationDone(event);
            break;
        case 9:
            OnAnimEventProjectileLoad();
            result = true;
            break;
        case 10:
            result = RaiseProjectileLaunched(event);
            break;
        case 16:
            result = OnAnimEventDetonateEmitter(event);
            break;
        case 0x21:
            result = OnAnimEventGameSpeed(event);
            break;
        case 0x26:
            result = OnAnimEventVFXInstant(event);
            break;
        }
    }
    return result;
}

// From src/Game/0x006953E0_EffectMatcher_InvalidWordIs.cpp
// FUNCTION: 0x006953E0
bool __stdcall EffectMatcher::InvalidWordIs(EffectMatcher* self, int value)
{
    return self->unk48 == value;
}

// From src/Game/0x00695750_CCCreature_SetRootMotionTargetYaw.cpp
// FUNCTION: 0x00695750
void CCCreature::SetRootMotionTargetYaw(float yaw)
{
    AnimBase* anim = (AnimBase*)((SEffectsHolder*)effects)->GetAnimation();
    if (anim != 0)
    {
        anim->easeYawFlag = 1;
        anim->rootMotionTargetYaw = yaw;
    }
}

// From src/Game/0x006972A0_CastRecordHolder_Get.cpp
// FUNCTION: 0x006972A0
CastRecord* CastRecordHolder::Get()
{
    if (unk8 == 0) {
        unk8 = new CastRecord();
    }
    return unk8;
}
