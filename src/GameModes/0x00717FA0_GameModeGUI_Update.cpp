// Candidate for 0x00717FA0 GameModeGUI::Update.

class CCParty {
public:
    void UpdateMemberGuiStats();
};

class LodManager {
public:
    void Update(float deltaTime);
};
extern LodManager g_lodManager;

namespace GUI {
class GUICharacterRecord {
public:
    char pad0[0xbc];
    bool shown;
    void UpdatePaperdoll(float dt);
};

class GUICharGen {
public:
    char pad0[0xbc];
    bool shown;
    void UpdatePaperdoll(float dt);
};
}

class GUISystem {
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
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void* GetScene(int id);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUISystem* guiSystem;
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    virtual void* GetClassInfo();   // 0x00
    virtual void* Clone();          // 0x04
    virtual void* RegisterClass();  // 0x08
    virtual void RegisterMessageHandlers(); // 0x0c
    virtual ~GameMode();            // 0x10
    virtual bool AcceptData(void* data);    // 0x14
    virtual void Enter();           // 0x18
    virtual void Leave(int arg);    // 0x1c
    virtual void Update(float dt);  // 0x20
    virtual void vf24();            // 0x24
    virtual void vf28();            // 0x28
    virtual unsigned char IsFinished();     // 0x2c
    virtual unsigned char IsInterruptible();// 0x30
    virtual void GetLoadKind();     // 0x34
    virtual bool SetLoadKind(unsigned short kind); // 0x38
    virtual void OnPausedChanged(bool paused);     // 0x3c
    virtual bool ShouldShowSelectionRings();       // 0x40
    virtual bool ShouldUpdateLod(); // 0x44
    virtual void vf48();            // 0x48
    virtual void vf4C();            // 0x4c
    virtual void vf50();            // 0x50
    virtual void vf54();            // 0x54
    virtual void UpdateCamera(float dt);           // 0x58
    virtual void GetCameraPose(void* a, void* b);  // 0x5c
    virtual void RetargetCamera();  // 0x60
    virtual void* IsInTargetingMode();             // 0x64
    virtual void SetLodBandEdges(); // 0x68
    virtual void vf6C();            // 0x6c
    virtual void UpdateCursorShape(float dt);      // 0x70
    virtual void UpdateInputContext();             // 0x74
    void ProcessGUIRequest();
};

class GameModeGUI : public GameMode {
public:
    virtual void Update(float dt);
};

// FUNCTION: 0x00717FA0
void GameModeGUI::Update(float dt)
{
    if (ShouldUpdateLod()) {
        g_lodManager.Update(dt);
    }
    UpdateInputContext();
    UpdateCursorShape(dt);
    GUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::GUICharacterRecord* a = (GUI::GUICharacterRecord*)gui->GetScene(8);
        if (a != 0 && a->shown) {
            a->UpdatePaperdoll(dt);
        }
        GUI::GUICharGen* b = (GUI::GUICharGen*)gui->GetScene(1);
        if (b != 0 && b->shown) {
            b->UpdatePaperdoll(dt);
        }
        GUI::GUICharacterRecord* c = (GUI::GUICharacterRecord*)gui->GetScene(0);
        if (c != 0 && c->shown) {
            c->UpdatePaperdoll(dt);
        }
    }
    if (g_clientExoApp->GetParty() != 0) {
        g_clientExoApp->GetParty()->UpdateMemberGuiStats();
    }
    ProcessGUIRequest();
}
