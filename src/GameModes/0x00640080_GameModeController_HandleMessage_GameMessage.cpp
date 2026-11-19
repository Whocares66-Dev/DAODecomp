class GameMode {
public:
    int pad0[0x5c / 4];
};

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;  // +0x158
};

extern CClientExoApp* g_clientExoApp;

namespace Messages {
__declspec(noinline) bool Send(void* param_1, void* param_2);
}

class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;  // +0x74
    bool HandleMessage_GameMessage(void* msg);
};

// FUNCTION: 0x00640080
bool GameModeController::HandleMessage_GameMessage(void* msg) {
    void* gui = g_clientExoApp->guiSystem;
    bool handled = Messages::Send(msg, gui);
    if (!handled) {
        GameMode* mode = currentModeObject;
        if (mode != 0) {
            handled = Messages::Send(msg, mode);
        }
    }
    return handled;
}
