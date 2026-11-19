// Candidate for 0x007AD100 PartyTactics::HandleMessage_DirtyPresetMessage.

class Stub {
public:
    void* GetAddress_0xC();
};

namespace SmartData {
class Attribute {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
};
}

class PartyTactics {
public:
    int pad0[0xe4 / 4];
    SmartData::Attribute dirty;
    bool HandleMessage_DirtyPresetMessage(void* message);
};

// FUNCTION: 0x007AD100
bool PartyTactics::HandleMessage_DirtyPresetMessage(void* message)
{
    Stub* s = (Stub*)&dirty;
    unsigned char* p = (unsigned char*)s->GetAddress_0xC();
    *p = 1;
    dirty.v9();
    return true;
}
