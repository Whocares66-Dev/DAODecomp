class CCCreatureStats;
class CCArea;

extern float DAT_00AE2E00;

class CreatureProperty {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual float GetTotal();
};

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

namespace SmartData {
template<class T> class Attribute {
public:
    int pad[4];
    T Get();
};
}

class CreaturePoolRef {
public:
    int ptr;
    unsigned char GetAvailable();
};

class CGameObject { public: virtual void vf0(); };
class CCObject : public CGameObject {};

class CCArea {
public:
    void RemoveObjectFromTeam(CGameObject* object, int team);
    void AddObjectToTeam(CGameObject* object, int team);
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
    virtual CCArea* GetArea();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void Play(int a, float b, float c, int d);

    char pad0[0x3c0];
    int team3C4;
    int team3C8;
    char pad1[0x7c4 - 0x3cc];
    SmartData::Attribute<CCCreatureStats*> stats;
    char pad2[0xb60 - 0x7d4];
    CreaturePoolRef creaturePoolRef;

    void ResetPooledCreature();
};

// FUNCTION: 0x006AB900
void CCCreature::ResetPooledCreature()
{
    if (creaturePoolRef.ptr != 0 && !creaturePoolRef.GetAvailable())
    {
        CCCreatureStats* s = stats.Get();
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
