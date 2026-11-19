// Candidate for 0x005D5460 CClientExoApp::UpdateGUI. Check: python tools/daocheck.py <this file>

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void Update(float delta, float time, int flag);
};

class GUIFloatyLayer {
public:
    void Update();
};
}

class FloatyLayer {
public:
    static void* Get();
};

class GameModeController {
public:
    char pad0[0x78];
    int currentMode;
};

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    char pad0[0x110];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    GUI::DragonAgeGUISystem* guiSystem;

    void UpdateGUI(float delta, float time);
};

// FUNCTION: 0x005D5460
void CClientExoApp::UpdateGUI(float delta, float time)
{
    guiSystem->Update(delta, time, 0);
    GameModeController* gmc = gameModeController;
    if (gmc != 0 && gmc->currentMode != 9) {
        GUI::GUIFloatyLayer* layer = (GUI::GUIFloatyLayer*)FloatyLayer::Get();
        layer->Update();
    }
}
