// Candidate for 0x006A9030 CCCreature::EnsurePartyTactics. Check: python tools/daocheck.py <this file>

class PartyTactics {
public:
    PartyTactics(unsigned int ownerId);
    virtual int GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    char pad[0xf0];
};

class Stub {
public:
    void* GetAddress_0xC();
};

namespace SmartData {
template <class T>
class Attribute {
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
    virtual void vf54(void* value);
    T Get();
    int pad[3];
};
}

class CCCreature {
public:
    int pad0;
    SmartData::Attribute<unsigned int> ownerId;   // 0x004
    int pad1[(0xC00 - 0x14) / 4];
    SmartData::Attribute<PartyTactics*> tactics;  // 0xC00
    void EnsurePartyTactics();
};

__declspec(noinline) void* Stub::GetAddress_0xC() { return (char*)this + 12; }

// FUNCTION: 0x006A9030
void CCCreature::EnsurePartyTactics()
{
    if (tactics.Get() == 0)
    {
        PartyTactics* created = new PartyTactics(ownerId.Get());
        tactics.vf54(created);
        (*(PartyTactics**)((Stub*)&tactics)->GetAddress_0xC())->RegisterClass();
    }
}
