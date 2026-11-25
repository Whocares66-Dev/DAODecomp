// Supply missing method and static declarations at the final field without changing layout.
#include "CCCreature.h"
#include "SEffectsHolder.h"




class CClientOptions {
public:
    static int GetCorpseLimit();
};

extern int g_timeBeforeDecay;
extern int DAT_00C35530;
extern int DAT_00C35534;


class CreaturePool;

// FUNCTION: 0x006BC670
void CCCreature::UpdateCorpseDecay(int dtMs)
{
    if (!IsDead())
        return;
    if (!HasTopDeathEffect(true))
        return;
    syncAlign.SetRate(0.0f);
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
            SetFade(*(float*)&dtMs, true);
            if ((int)remain <= s_corpseDecayStepMs && !*reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x794))
                DecayCorpse(false);
            dtMs = CGameObject_data.Get();
            reinterpret_cast<ECBase::ECDynArray<void*>*>(&s_pendingCorpseIds)->RemoveValue(reinterpret_cast<void* const&>(dtMs));
            return;
        }
        dtMs = CGameObject_data.Get();
        s_pendingCorpseIds.FindOrAppend((unsigned int&)dtMs);
        return;
    }
    SetFade(0.0f, false);
    DecayCorpse(true);
    if (*reinterpret_cast<CreaturePool**>(reinterpret_cast<char*>(this) + 0xB60) != 0)
        SetActive(false);
    dtMs = CGameObject_data.Get();
    reinterpret_cast<ECBase::ECDynArray<void*>*>(&s_pendingCorpseIds)->RemoveValue(reinterpret_cast<void* const&>(dtMs));
}
