// Candidate for 0x00619410 GUI::GUILogin::HandleMessage_SetForwardingIdMessage.

namespace GUI {

class ForwardingIdHandler {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual bool SetForwardingId(void* message);
};

class GUILogin {
public:
    int pad0[0x2e0 / 4];
    ForwardingIdHandler forwardingIdHandler;
    bool HandleMessage_SetForwardingIdMessage(void* message);
};

}

// FUNCTION: 0x00619410
bool GUI::GUILogin::HandleMessage_SetForwardingIdMessage(void* message) {
    forwardingIdHandler.SetForwardingId((char*)message + 4);
    return true;
}
