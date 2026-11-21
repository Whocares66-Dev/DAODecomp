// Candidate for 0x006ACA10 CCCreature::UpdateCanLevelUp.

class CreatureProperty {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual float GetMaxValue();
};

extern "C" void __cdecl _invalid_parameter_noinfo();
class CreatureProperties {
public:
    int unk0;
    CreatureProperty** begin;
    CreatureProperty** end;
    unsigned size() const { return begin == 0 ? 0 : unsigned(end-begin); }
    CreatureProperty** GetProperty(unsigned id);
    __forceinline CreatureProperty*& operator[](unsigned id) {
        if (!(id < size())) _invalid_parameter_noinfo();
        return begin[id];
    }
    __forceinline CreatureProperty** AtI(unsigned id) {
        if (id < size()) return &(*this)[id];
        return &dflt;
    }
    static CreatureProperty* dflt;
    __forceinline float Value(unsigned id) {
        if (id < size() && *AtI(id)) return (*GetProperty(id))->GetMaxValue();
        return 0.0f;
    }
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties props;  // 0x190
};

namespace SmartData {
template<class T> class Attribute {
public:
    int pad[4];
    T Get();
};
}

class Notifications {
public:
    void SetLevelUp(unsigned int id, bool extra);
};

class CCParty {
public:
    char pad0[0x330];
    Notifications notifications;  // 0x330
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class Stub {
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
    virtual void vf21(bool flag);
    bool GetByte_0xC();
};

class CCCreature {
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

    SmartData::Attribute<unsigned int> idAttr;        // 0x004
    char pad0[0x7c4 - 0x14];
    SmartData::Attribute<CCCreatureStats*> stats;     // 0x7C4
    char pad1[0xb84 - 0x7c4 - 0x10];
    Stub stub;                                        // 0xB84

    void UpdateCanLevelUp();
};

// FUNCTION: 0x006ACA10
void CCCreature::UpdateCanLevelUp()
{
    float v9 = stats.Get()->props.Value(0x22);
    float v10 = stats.Get()->props.Value(0x23);
    float partial = v10 + v9;
    float v11 = stats.Get()->props.Value(0x24);
    float sum = v11 + partial;
    bool flag;
    flag = sum > 0.0f;
    if ((bool)stub.GetByte_0xC() != flag)
    {
        unsigned int id = idAttr.Get();
        if (g_clientExoApp->GetParty()->IsInParty(id) != 0)
        {
            unsigned int id2 = idAttr.Get();
            CCParty* party = g_clientExoApp->GetParty();
            party->notifications.SetLevelUp(id2, flag);
        }
        else
        {
            unsigned int id2 = idAttr.Get();
            CCParty* party = g_clientExoApp->GetParty();
            party->notifications.SetLevelUp(id2, false);
        }
        stub.vf21(flag);
    }
}
