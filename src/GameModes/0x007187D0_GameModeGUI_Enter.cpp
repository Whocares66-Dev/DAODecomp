namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0[7];
};
}

class SceneAttr {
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
    virtual void SetValue(bool value);
    int pad[3];
};

class InputModes {
public:
    static void* Get();
    void Activate(int* slot, std::wstring* name);
};

namespace GUI {
class DragonAgeGUISystem {
public:
    void SelectDefaultCharacter();
    void ShowOnlyFullScreen(unsigned int sceneId);
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
    void SetPaused(int paused, int unk);
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    void Enter();
    char pad0[0x84];
};

class GameModeGUI : public GameMode {
public:
    SceneAttr closeSceneCompletely;
    unsigned char wasPaused;
    unsigned char field95;
    char pad96[2];
    int screen;
    void Enter();
};

// FUNCTION: 0x007187D0
void GameModeGUI::Enter()
{
    closeSceneCompletely.SetValue(false);
    field95 = 1;
    GameMode::Enter();
    {
        std::wstring name(L"GameModeGUI");
        int slot = 0;
        ((InputModes*)InputModes::Get())->Activate(&slot, &name);
    }
    wasPaused = ((Stub*)((char*)g_clientExoApp + 0xd8))->GetByte_0xC();
    g_clientExoApp->SetPaused(1, 0);
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        gui->SelectDefaultCharacter();
        gui->ShowOnlyFullScreen(screen);
    }
}
