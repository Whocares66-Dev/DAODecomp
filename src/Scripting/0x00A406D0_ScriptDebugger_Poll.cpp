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
    virtual void slot16();
    virtual void slot17();
    virtual int PollSlot18(void* buf, int* pos);
    virtual void PollSlot19();
};

class ScriptOwner {
public:
    char pad0[0x1968];
    ScriptTransport* transport;
};

class ScriptDebugger {
public:
    int Poll();
    int ProcessCommand(int* pos);
private:
    ScriptOwner* owner;
    int unk04;
    void* buf08;
    int pos;
};

// FUNCTION: 0x00A406D0
int ScriptDebugger::Poll()
{
    pos = 0x1000;
    if (owner->transport->PollSlot18(&buf08, &pos) == 1) {
        int local = 0;
        do {
            if (ProcessCommand(&local) == 0) {
                return 0;
            }
        } while (local < pos);
        pos = 0x1000;
    }
    owner->transport->PollSlot19();
    return 1;
}
