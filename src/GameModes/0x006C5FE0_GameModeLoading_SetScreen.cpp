namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34(int sceneId);
    virtual void vf38(int sceneId);
};
}

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;
    int pad1[(0x158 - 0x118) / 4];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GameModeLoading {
public:
    int pad0[0x5c / 4];
    int modeNumber;
    int pad1[(0x14c - 0x60) / 4];
    int screen;
    void SetScreen(int newScreen);
};

// FUNCTION: 0x006C5FE0
void GameModeLoading::SetScreen(int newScreen)
{
    int old = screen;
    if (newScreen != old) {
        if (old != -1) {
            g_clientExoApp->guiSystem->vf38(old);
        }
        screen = newScreen;
        if (newScreen != -1) {
            int cur = modeNumber;
            if (g_clientExoApp->gameModeController->GetGameMode() == cur) {
                g_clientExoApp->guiSystem->vf34(screen);
            }
        }
    }
}
