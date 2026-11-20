class TutorialControl {
public:
    void SetEnabled(unsigned char enabled);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorial;   // 0x498
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {

class GUISystem {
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
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void NoOp_74();
};

class GUIScene {
public:
    void OnShow();
    int pad0[0x2E];                  // 0x00..0xB7
    GUI::GUISystem* system;               // 0xB8
};

class GUIMainMenu : public GUIScene {
public:
    void OnShow();
};

}

// FUNCTION: 0x0072E130
void GUI::GUIMainMenu::OnShow()
{
    if (g_clientExoApp->GetModule() != 0) {
        if (g_clientExoApp->GetModule()->tutorial != 0) {
            CCModule* m = g_clientExoApp->GetModule();
            m->tutorial->SetEnabled(0);
        }
    }
    system->NoOp_74();
    GUIScene::OnShow();
}
