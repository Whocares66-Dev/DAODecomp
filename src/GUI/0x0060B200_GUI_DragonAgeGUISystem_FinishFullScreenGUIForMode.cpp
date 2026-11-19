class SaveGame {
public:
    bool CreateCharacterFolder();
};

class GameModeGUI {
public:
    void SetFinished();
};

class GameModeCharGen {
public:
    void RefreshPaperdoll();
    void SetFinished();
};

class GameModeTable {
public:
    char pad0[0xc];
    GameModeGUI* gui3;
    char pad1[0x2c - 0x10];
    GameModeCharGen* mode11;
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeTable* modes;
    char pad1[0x78 - 0x5c];
    int currentMode;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x14c - 0x118];
    SaveGame* saveGame;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class DragonAgeGUISystem {
public:
    static void FinishFullScreenGUIForMode();
};
}

// FUNCTION: 0x0060B200
void GUI::DragonAgeGUISystem::FinishFullScreenGUIForMode()
{
    GameModeController* gmc = g_clientExoApp->gameModeController;
    switch (gmc->currentMode) {
    case 3: {
        GameModeGUI* gui = gmc->modes->gui3;
        if (gui != 0) {
            gui->SetFinished();
        }
        break;
    }
    case 0xb: {
        GameModeCharGen* cg = gmc->modes->mode11;
        if (cg != 0) {
            SaveGame* sg = g_clientExoApp->saveGame;
            if (sg != 0 && sg->CreateCharacterFolder()) {
                cg->RefreshPaperdoll();
                cg->SetFinished();
            }
        }
        break;
    }
    }
}
