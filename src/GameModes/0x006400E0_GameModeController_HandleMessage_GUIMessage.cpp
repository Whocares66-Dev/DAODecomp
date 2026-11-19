class GuiSystem;

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;  // +0x158
};

extern CClientExoApp* g_clientExoApp;

class Messages {
public:
    static bool Send(void* param_1, void* param_2);
};

class GameModeController {
public:
    bool HandleMessage_GUIMessage(void* msg);
};

// FUNCTION: 0x006400E0
bool GameModeController::HandleMessage_GUIMessage(void* msg) {
    GuiSystem* gui = g_clientExoApp->guiSystem;
    return Messages::Send(msg, gui);
}
