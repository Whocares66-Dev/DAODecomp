// Candidate for 0x006C2010 CCCreature::OnCreated.

// Avoid the SDK's long/int intrinsic declaration collision with intrin.h.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#pragma inline_depth(0)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#pragma inline_depth(255)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
// The effect header's legacy one-parameter vector is distinct from the STL vector.
#define vector EffectVector
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#undef vector
#pragma intrinsic(_ReadWriteBarrier)
int __cdecl rand();

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
};

class CAppearance {
public:
    char pad0[0x50];
    unsigned char gender;
    char pad1[0x58 - 0x51];
    unsigned short appearanceType;
};

class MovementController {
public:
    void SetAppearanceType(unsigned short appearanceType, int gender);
};

class CCModule {
public:
    int SetNamedSlot(ECBase::ECString* a, int b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;



class CCObject {
public:
    virtual ~CCObject();
    void AddInteractiveEffect();
};

class CCCreature : public CCObject {
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual int GetModelLodLevel();
    virtual void vf26();
    virtual void vf27();
    virtual void SEffectsHolder_OnSyncEffectApplied(CGameEffect* effect);
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void ReleaseAnimationState();
    virtual bool IsDead();
    virtual int LoadTemplate(void* resref, bool flag, void* tag);
    virtual void OnCreated(int gffStruct);
    virtual ~CCCreature() {}

    SmartData::Attribute attr4;             // 0x4
    char pad0[0x70 - 5];
    char effects[0xB8 - 0x70];              // 0x70: abstract SEffectsHolder subobject
    std::wstring tagText;                   // 0xB8
    char pad2[0x2E0 - 0xB8 - sizeof(std::wstring)];
    ScriptVariableTable scriptVariables;          // 0x2E0
    char pad3[0x7B0 - 0x2E1];
    CAppearance* appearance;                // 0x7B0
    char pad4[0xA30 - 0x7B4];
    MovementController movementController;  // 0xA30
    void SetControllerInteractionCount(unsigned char count);
    int IsHostileTo(int otherId);
    int GetGender();
    void ResetCall(int v);
    int ResetTwitchCountdown(int initial);
    int LoadAppearance(int a, int b, int c, int d);
};

int CCCreature::GetGender()
{
    return appearance->gender;
}

#pragma strict_gs_check(on)
// FUNCTION: 0x006C2010
void CCCreature::OnCreated(int gffStruct)
{
    if (&scriptVariables != 0)
    {
        struct { int a, b; } key;
        key.a = 0;
        key.b = 0xb;
        bool hasLocal = scriptVariables.ForScript_GetLocalInt(&key) != 0;
        if (hasLocal)
        {
            SetControllerInteractionCount(0);
        }
    }
    CAppearance* a = appearance;
    unsigned short type = a->appearanceType;
    int gender = GetGender();
    MovementController &mc = movementController;
    _ReadWriteBarrier();
    mc.SetAppearanceType(type, gender);
    int attr = attr4.Get();
    g_clientExoApp->GetModule()->SetNamedSlot((ECBase::ECString*)&tagText, attr);
    CAppearance* ap = appearance;
    LoadAppearance((int)ap, (int)gffStruct, 0, 1);
    int id = g_clientExoApp->GetControlledCreatureId();
    if (!IsHostileTo(id))
    {
        ResetTwitchCountdown(rand() % 5000);
    }
    else
    {
        ResetTwitchCountdown(-(int)CRules::GetGlobalFloat(13, 0x3fc13de1, 0.0f));
    }
    if (((SEffectsHolder*)effects)->HasTopDeathEffect(false))
    {
        AddInteractiveEffect();
    }
    ECBase::ECString label;
    ECBase::ECString::Format(&label, (unsigned short*)L"(%u)%ls", attr4.Get(), tagText.c_str());
    CCCreature* self = this;
    self->SEffectsHolder_OnSyncEffectApplied((CGameEffect*)((std::wstring&)label).c_str());
    self->GetModelLodLevel();
}
