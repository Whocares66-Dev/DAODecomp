// Candidate for 0x00A3D220 ScriptDebugger::EndSession. Check: python tools/daocheck.py <this file>

namespace ECMemory {
    void operator_delete(void* p);
}

class ScriptTransport {
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot0A();
    virtual void slot0B();
    virtual void slot0C();
    virtual void slot0D();
    virtual void slot0E();
    virtual void slot0F();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void EndSessionSlot();
};

class ScriptOwner {
public:
    char pad0[0x1968];
    ScriptTransport* transport;
};

class ScriptDebugger {
public:
    void EndSession();
private:
    ScriptOwner* owner;
    int unk04;
    void* buf08;
    int unk0C;
    void* buf10;
};

// FUNCTION: 0x00A3D220
void ScriptDebugger::EndSession()
{
    if (buf08 != 0) {
        ECMemory::operator_delete(buf08);
        buf08 = 0;
    }
    if (buf10 != 0) {
        ECMemory::operator_delete(buf10);
        buf10 = 0;
    }
    owner->transport->EndSessionSlot();
}
