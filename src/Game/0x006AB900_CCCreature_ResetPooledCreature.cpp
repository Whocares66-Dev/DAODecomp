#include "SmartData/Attribute.h"
#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CCCreatureStats;
class CCArea;

extern float DAT_00AE2E00;



extern "C" void __cdecl _invalid_parameter_noinfo();
class CreatureProperties {
public:
    int unk0;
    CreatureProperty** first;
    CreatureProperty** last;
    CreatureProperty** GetProperty(unsigned index);
    __forceinline unsigned size() { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline CreatureProperty*& operator[](unsigned index) {
        if (index >= size()) _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline CreatureProperty** AtInline(unsigned index) {
        if (index < size()) return &(*this)[index];
        return 0;
    }
    __forceinline float GetFloat(unsigned index) {
        if (index < size() && *AtInline(index))
            return (*GetProperty(index))->GetTotal();
        return 0.0f;
    }
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties props;
    void SetCurrent(unsigned int id, float value, int flag);
};

class CreaturePoolRef {
public:
    int ptr;
    unsigned char GetAvailable();
};

class CCObject : public CGameObject {};

class CCArea {
public:
    void RemoveObjectFromTeam(CGameObject* object, int team);
    void AddObjectToTeam(CGameObject* object, int team);
};

class CCCreature : public CCObject {
public:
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
    virtual CCArea* GetArea();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void Play(int a, float b, float c, int d);

    char pad0[0x3c4 - sizeof(CCObject)];
    int team3C4;
    int team3C8;
    char pad1[0x7c4 - 0x3cc];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;
    char pad2[0xb60 - 0x7d4];
    CreaturePoolRef creaturePoolRef;

    void ResetPooledCreature();
};

// FUNCTION: 0x006AB900
void CCCreature::ResetPooledCreature()
{
    if (creaturePoolRef.ptr != 0 && !creaturePoolRef.GetAvailable())
    {
        CCCreatureStats* s = reinterpret_cast<CCCreatureStats*>(stats.Get());
        if (s != 0)
        {
            CreatureProperties* props = &s->props;
            float v = props->GetFloat(7);
            s->SetCurrent(7, v, 1);
            v = props->GetFloat(8);
            s->SetCurrent(8, v, 1);
        }

        CCArea* area = GetArea();
        if (area != 0)
        {
            area->RemoveObjectFromTeam(this, team3C4);
            team3C4 = team3C8;
            area->AddObjectToTeam(this, team3C8);
        }
        Play(1, 1.0f, DAT_00AE2E00, 1);
    }
}
