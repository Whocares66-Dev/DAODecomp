// Candidate for 0x007EAB50 CCVisualEffect::SetPhase.
#include "ECBase/ECString.h"


class AnimBase {
public:
    bool HasAnimationById(unsigned int animId, void* arg);
};

class EffectsHolderStub {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual AnimBase* GetAnimation();
};

struct SetPhaseEntry {
    unsigned int phase;
    unsigned short animId;
    unsigned short pad;
};

class CCVisualEffect {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    char pad0[0x6c];
    EffectsHolderStub holder; // +0x70
    char pad1[0x444 - 0x74];
    int phase; // +0x444
    void PlayPhaseSound(int p);
    void PlayPhaseAnimation(unsigned short animationId);
    bool SetPhase(int phase);
};

// The name is the caller's temporary, built before the effects holder is reached (no /GS buffer cookie).
static __forceinline bool HasAnimationNamed(const ECBase::ECString& arg, CCVisualEffect* self, unsigned short animId)
{
    EffectsHolderStub* h = (EffectsHolderStub*)((char*)self + 0x70);
    return h->GetAnimation()->HasAnimationById(animId, (ECBase::ECString*)&arg);
}

// FUNCTION: 0x007EAB50
bool CCVisualEffect::SetPhase(int phase)
{
    static SetPhaseEntry s_phaseAnimationTable[6] = { {0, 0, 0}, {1, 500, 0}, {2, 502, 0}, {3, 501, 0}, {4, 503, 0}, {5, 0, 0} };
    bool result = false;
    unsigned short animId = 0;
    unsigned int i = 6;
    do {
        i = i - 1;
        if (s_phaseAnimationTable[i].phase == (unsigned int)phase) {
            animId = s_phaseAnimationTable[i].animId;
            break;
        }
    } while (i > 0);
    bool ok;
    ok = HasAnimationNamed(L"", this, animId);
    if (ok) {
        PlayPhaseSound(phase);
        this->phase = phase;
        PlayPhaseAnimation(animId);
        result = true;
    }
    Slot25();
    return result;
}
