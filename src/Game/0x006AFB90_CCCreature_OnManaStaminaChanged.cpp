extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x006AFB90 CCCreature::OnManaStaminaChanged. Check: python tools/daocheck.py <this file>

class CCObject {
public:
    int IsEventEnabled(unsigned int key);
};

class CScriptEvent {
public:
    CScriptEvent();
    char pad[0x50];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1AC];
    AIMaster* aiMaster;
};

class CreatureProperty {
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
    virtual float vf9();
};

class CreatureProperties {
public:
    int unk0;
    CreatureProperty** begin;
    CreatureProperty** end;
    unsigned size() const { return begin == 0 ? 0 : unsigned(end-begin); }
    CreatureProperty** GetProperty(int id);
    __forceinline CreatureProperty*& operator[](unsigned id) {
        if (!(id < size())) _invalid_parameter_noinfo();
        return begin[id];
    }
    __forceinline float Value(unsigned id) {
        static CreatureProperty* const empty = 0;
        CreatureProperty* const* p = id < size() ? &(*this)[id] : &empty;
        if(*p) return (*GetProperty(id))->vf9();
        return 0.0f;
    }
};

class CCCreatureStats { public: int pad0[0x190/4]; CreatureProperties properties; };

class Stub {
public:
    CCCreatureStats** GetAddress_0xC();
};

class CCCreatureStats;

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
    char pad[0x10];
};
}

extern CClientExoApp* g_clientExoApp;

class CCCreature : public CCObject {
public:
    char pad0[4];
    SmartData::Attribute<int> attr4;     // 0x04
    char pad1[0x7C4 - 0x14];
    SmartData::Attribute<CCCreatureStats*> stats;  // 0x7C4
    void OnManaStaminaChanged(float oldValue);
};

// FUNCTION: 0x006AFB90
void CCCreature::OnManaStaminaChanged(float oldValue)
{
    float local = 0.0f;
    CCCreatureStats* s = stats.Get();
    if (s != 0)
    {
        CCCreatureStats* obj = *((Stub*)&stats)->GetAddress_0xC();
        CreatureProperties* props = &obj->properties;
        float v = props->Value(8);
        local = v;
    }
    if (oldValue > 0.0f && local <= 0.0f && IsEventEnabled(0x40) == 1)
    {
        CScriptEvent* a6 = new CScriptEvent();
        int* ip = (int*)a6;
        ip[0x20 / 4] = 0x40;
        ip[0x24 / 4] = attr4.Get();
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, attr4.Get(), attr4.Get(), 10, (int)a6);
    }
}
