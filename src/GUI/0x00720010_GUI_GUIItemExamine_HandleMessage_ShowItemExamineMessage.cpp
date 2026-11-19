// Candidate for 0x00720010 GUI::GUIItemExamine::HandleMessage_ShowItemExamineMessage.

namespace GUI {

class DragonAgeGUISystem {
public:
    void ShowAndPushScene(unsigned int sceneId);
};

class SubObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21(int arg);
};

class GUIItemExamine {
public:
    bool HandleMessage_ShowItemExamineMessage(int param_1);
    int pad0[0xc0 / 4];
    SubObject sub0xC0;
    int pad1[(0xe8 - 0xc4) / 4];
    SubObject sub0xE8;
    int pad2[(0xf8 - 0xec) / 4];
    SubObject sub0xF8;
};

}

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00720010
bool GUI::GUIItemExamine::HandleMessage_ShowItemExamineMessage(int param_1)
{
    sub0xC0.Slot21(param_1 + 4);
    sub0xE8.Slot21((unsigned char)*(unsigned char*)(param_1 + 0x20));
    sub0xF8.Slot21((unsigned char)*(unsigned char*)(param_1 + 0x21));
    GUI::DragonAgeGUISystem* gs = g_clientExoApp->guiSystem;
    if (gs != 0) {
        gs->ShowAndPushScene(0x3a);
    }
    return true;
}
