// Candidate for 0x007183C0 GameModeGUI::SetScreen.

namespace GUI {
class DragonAgeGUISystem {
public:
    void ShowOnlyFullScreen(unsigned int sceneId);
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

class GameModeGUI {
public:
    int pad0[0x98 / 4];
    int screen;
    void SetScreen(int screenId);
};

// FUNCTION: 0x007183C0
void GameModeGUI::SetScreen(int screenId)
{
    screen = screenId;
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (g_clientExoApp->gameModeController->GetGameMode() == 3 && gui != 0) {
        gui->ShowOnlyFullScreen(screen);
    }
}
