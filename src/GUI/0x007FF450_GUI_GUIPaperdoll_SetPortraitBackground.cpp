// Candidate for 0x007FF450 GUI::GUIPaperdoll::SetPortraitBackground.

class CCParty {
public:
    unsigned int GetHero();  // 0x0062F390
};

class CClientExoApp {
public:
    CCParty* GetParty();  // 0x005D57C0
    int GetCreatureById(unsigned int id);  // 0x005D58C0
};

extern CClientExoApp* g_clientExoApp;

struct PortraitHolder;
struct Owner598;

// Object whose vtable slot 0x54 takes one float.
class PortraitParam {
public:
    virtual void unkSlot0();
    virtual void unkSlot1();
    virtual void unkSlot2();
    virtual void unkSlot3();
    virtual void unkSlot4();
    virtual void unkSlot5();
    virtual void unkSlot6();
    virtual void unkSlot7();
    virtual void unkSlot8();
    virtual void unkSlot9();
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void unkSlot12();
    virtual void unkSlot13();
    virtual void unkSlot14();
    virtual void unkSlot15();
    virtual void unkSlot16();
    virtual void unkSlot17();
    virtual void unkSlot18();
    virtual void unkSlot19();
    virtual void unkSlot20();
    virtual void SetValue(float v);
};

struct PortraitHolder {
    char pad0[0x6c];
    PortraitParam param;
};

class Stub {
public:
    PortraitHolder** GetAddress_0xC();  // Stub::GetAddress_0xC 0x403C70
};

namespace SmartData {
class Attribute : public Stub {
public:
    Owner598* Get();  // 0x0053CC40
};
}

struct Owner598 {
    char pad0[0x598];
    SmartData::Attribute attr598;
};

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x5c];
    SmartData::Attribute attr;
    void SetPortraitBackground(float value);
};
}

// FUNCTION: 0x007FF450
void GUI::GUIPaperdoll::SetPortraitBackground(float value)
{
    PortraitHolder** h = attr.Get()->attr598.GetAddress_0xC();
    (*h)->param.SetValue(value);

    if (g_clientExoApp->GetParty() != 0) {
        unsigned int hero = g_clientExoApp->GetParty()->GetHero();
        Owner598* cr = (Owner598*)g_clientExoApp->GetCreatureById(hero);
        if (cr != 0) {
            if (cr->attr598.Get() != 0) {
                PortraitHolder** h2 = cr->attr598.GetAddress_0xC();
                (*h2)->param.SetValue(value);
            }
        }
    }
}
