namespace ECBase { template<class T> class ECDynArray { public: void FindOrAppend(T* value); }; }

// Supply missing method and static declarations at the final field without changing layout.
#define unk7B0 unk7B0; static int s_corpseFadeMs; static int s_corpseDecayStepMs; static ECBase::ECDynArray<unsigned int> s_pendingCorpseIds; bool CanCorpseDecay(); void SetDecayDelay(int delay); void DecayCorpse(bool atEnd); void UpdateCorpseDecay(int dtMs)
#include "SyncAlignLegacy.h"
#undef unk7B0
#include "SEffectsHolder.h"

class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};



class CClientOptions {
public:
    static int GetCorpseLimit();
};

extern int g_timeBeforeDecay;
extern int DAT_00C35530;
extern int DAT_00C35534;

class CCObject {
public:
    virtual void vf0();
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
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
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
    virtual void SetActive(bool active);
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
    virtual int IsDead();

    void SetFade(float alpha, bool flag);
};

class CreaturePool;

// FUNCTION: 0x006BC670
void CCCreature::UpdateCorpseDecay(int dtMs)
{
    if (!reinterpret_cast<CCObject*>(this)->IsDead())
        return;
    if (!reinterpret_cast<SEffectsHolder*>(&animIface)->HasTopDeathEffect(true))
        return;
    reinterpret_cast<SyncAlign*>(pad744)->SetRate(0.0f);
    if (!CanCorpseDecay())
        return;

    int count;
    if (DAT_00C35530 == 0)
        count = 0;
    else
        count = (DAT_00C35534 - DAT_00C35530) >> 2;
    unsigned int limit = CClientOptions::GetCorpseLimit();
    if ((unsigned int)count > (unsigned int)limit)
        SetDecayDelay(0);

    int& decayTime = *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0xC88);
    decayTime = decayTime + dtMs;
    int t = decayTime;
    if (t < g_timeBeforeDecay)
    {
        int delta = g_timeBeforeDecay - t;
        int remain = delta & ((delta < 0) - 1);
        // VC8 uses the incoming argument slot for the x87 integer load and the rounded fade value.
        static_cast<volatile int&>(dtMs) = remain;
        if ((int)remain < s_corpseFadeMs)
        {
            *(float*)&dtMs = (float)dtMs / (float)s_corpseFadeMs;
            reinterpret_cast<CCObject*>(this)->SetFade(*(float*)&dtMs, true);
            if ((int)remain <= s_corpseDecayStepMs && !*reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x794))
                DecayCorpse(false);
            dtMs = attr.Get();
            reinterpret_cast<Core*>(&s_pendingCorpseIds)->VectorRemoveValue<void*>(&dtMs);
            return;
        }
        dtMs = attr.Get();
        s_pendingCorpseIds.FindOrAppend((unsigned int*)&dtMs);
        return;
    }
    reinterpret_cast<CCObject*>(this)->SetFade(0.0f, false);
    DecayCorpse(true);
    if (*reinterpret_cast<CreaturePool**>(reinterpret_cast<char*>(this) + 0xB60) != 0)
        reinterpret_cast<CCObject*>(this)->SetActive(false);
    dtMs = attr.Get();
    reinterpret_cast<Core*>(&s_pendingCorpseIds)->VectorRemoveValue<void*>(&dtMs);
}
