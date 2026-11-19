class GuiSystem;

class CClientExoApp {
public:
    char pad0[0x150];
    GuiSystem* guiSystem;  // +0x150
};

extern CClientExoApp* g_clientExoApp;

class Messages {
public:
    static bool Send(void* param_1, void* param_2);
};

class GameModeController {
public:
    bool HandleMessage_LoadGameMessage(void* msg);
};

// FUNCTION: 0x00640140
bool GameModeController::HandleMessage_LoadGameMessage(void* msg) {
    GuiSystem* gui = g_clientExoApp->guiSystem;
    return Messages::Send(msg, gui);
}
