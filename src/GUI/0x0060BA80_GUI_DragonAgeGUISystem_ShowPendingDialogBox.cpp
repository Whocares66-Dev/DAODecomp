namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read();
};

bool Send(Message* message, void* receiver);
}

namespace GUI {
class ShowDialogBoxMessage : public Messages::Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
};
}

class GameModeGUI {
public:
    void SetScreen(int screenId);
};

struct GameModeTable {
    GameModeGUI* modes[8];
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeTable* modeTable;
    char pad1[0x78 - 0x5c];
    int currentMode;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    void SetGameMode(int mode, int force, void* data);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class DragonAgeGUISystem {
public:
    char pad0[0x1f9];
    bool popupPending;
    bool dialogBoxUp;
    bool ShowPendingDialogBox();
};
}

// FUNCTION: 0x0060BA80
bool GUI::DragonAgeGUISystem::ShowPendingDialogBox()
{
    GameModeGUI* gm;
    bool result = false;
    if (popupPending) {
        result = true;
        popupPending = false;
        dialogBoxUp = true;
        GameModeController* gmc = g_clientExoApp->gameModeController;
        int mode = gmc->currentMode;
        if (mode != 3 && mode != 8 && mode != 0xb && mode != 2) {
            g_clientExoApp->SetGameMode(3, 0, 0);
            gmc = g_clientExoApp->gameModeController;
            gm = gmc->modeTable->modes[3];
            if (gm)
                gm->SetScreen(0x1e);
        }
        GUI::ShowDialogBoxMessage msg;
        Messages::Send(&msg, this);
    }
    return result;
}
