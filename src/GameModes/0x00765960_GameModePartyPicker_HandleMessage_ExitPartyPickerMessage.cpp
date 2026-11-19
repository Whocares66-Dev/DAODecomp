class GuiSystem {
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
    virtual void unkSlotA();
    virtual void unkSlotB();
    virtual void unkSlotC();
    virtual void unkSlotD(int code);
};

struct CClientExoApp_data {
    char pad0[0x158];
    GuiSystem* guiSystem;
};

class CClientExoApp {
public:
    CClientExoApp_data CClientExoApp_data;
};

extern CClientExoApp* g_clientExoApp;

class GameModePartyPicker {
public:
    char pad0[0xa1];
    bool leaving;
    char pad1[0xd4 - 0xa2];
    float phaseTimer;
    bool HandleMessage_ExitPartyPickerMessage(void* msg);
};

// FUNCTION: 0x00765960
bool GameModePartyPicker::HandleMessage_ExitPartyPickerMessage(void* msg)
{
    g_clientExoApp->CClientExoApp_data.guiSystem->unkSlotD(0x22);
    phaseTimer = 0.0f;
    return leaving = true;
}
