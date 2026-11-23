#include "EffectVectorStorage.h"
// Candidate for 0x006BBCB0 CCCreature::RefreshPoolMemberState.

#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
class CCParty {
public:
    int IsInPartyPool(unsigned int value);
    void RebuildBar();
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetControlledCreatureId();
};
extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    int GetObject(unsigned int index);
};

class CCCreatureStats {
public:
    void SetQuickbarLocked(unsigned char locked);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index);
};
}

namespace SmartData {
template<class T> class Attribute {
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
    virtual void SetValue(T v);
    T Get();
    int unk[3];
};

} // namespace SmartData

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int> idAttr;                    // 0x004
    char pad1[0x70 - 0x14];
    EffectsHolder effects;                // 0x070
    char pad2[0x5D4 - 0x78];
    SmartData::Attribute<bool> paralyzed;          // 0x5D4
    SmartData::Attribute<bool> poisoned;           // 0x5E4
    SmartData::Attribute<bool> canChangeEquipment; // 0x5F4
    SmartData::Attribute<bool> isSummonedCreature; // 0x604
    SmartData::Attribute<unsigned int> summonedCreatureId;  // 0x614
    char pad3[0x7C4 - 0x624];
    SmartData::Attribute<CCCreatureStats*> stats;         // 0x7C4
    char pad4[0xC3D - 0x7D4];
    unsigned char effectsDirty;           // 0xC3D
    bool HasParalyzeEffect();
    bool HasPoisonEffect();
    void RefreshEffectList();
    void RefreshInputEffectGroups();
    void RefreshPoolMemberState();
};

// FUNCTION: 0x006BBCB0
void CCCreature::RefreshPoolMemberState()
{
    if (effectsDirty != 0)
    {
        effectsDirty = 0;
        struct { CCParty* party; bool canChange; } locals;
        locals.party = g_clientExoApp->GetParty();
        if (locals.party != 0 && locals.party->IsInPartyPool(idAttr.Get()))
        {
            paralyzed.SetValue(HasParalyzeEffect());
            poisoned.SetValue(HasPoisonEffect());
            CCCreatureStats* st = stats.Get();
            unsigned int flags = effects.GetEffectsFlags();
            st->SetQuickbarLocked((unsigned char)((flags >> 8) & 1));
            flags = effects.GetEffectsFlags();
            locals.canChange = ((flags >> 9) & 1) == 0;
            canChangeEquipment.SetValue(locals.canChange);
            RefreshEffectList();
            int controlled;
            if (g_clientExoApp == 0)
                controlled = -1;
            else
                controlled = g_clientExoApp->GetControlledCreatureId();
            if (controlled == (int)idAttr.Get())
                RefreshInputEffectGroups();

            EffectMatcherVector matchers(0);
            EffectMatcher m;
            m.fn = (void*)&EffectMatcher::TypeIs;
            m.arg = 0x3f1;
            m.flag = 0;
            matchers.PushBack(&m);
            EffectVectorStorage<void*> outVec(0);
            if (effects.vf08() != 0)
            {
                effects.vf08()->CollectEffectsMatchingPattern(&outVec, &matchers);
            }
            if ((outVec._Myfirst == 0 ? 0 : (unsigned)(((int)outVec._Mylast - (int)outVec._Myfirst) >> 2)) == 1)
            {
                unsigned int id = idAttr.Get();
                void** slot = ((ECBase::ECDynArray<void*>*)&outVec)->At(0);
                if ((unsigned int)((CDataArrays*)*slot)->GetObject(0) == id)
                {
                    isSummonedCreature.SetValue(false);
                    summonedCreatureId.SetValue(((CDataArrays*)*((ECBase::ECDynArray<void*>*)&outVec)->At(0))->GetObject(1));
                }
                else
                {
                    isSummonedCreature.SetValue(true);
                    summonedCreatureId.SetValue(-1);
                }
            }
            else
            {
                isSummonedCreature.SetValue(false);
                summonedCreatureId.SetValue(-1);
            }
            locals.party->RebuildBar();
        }
    }
}



