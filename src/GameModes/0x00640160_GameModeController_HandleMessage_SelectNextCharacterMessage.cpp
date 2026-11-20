class GameMode {
public:
    int pad0[0x5c / 4];
    int unk5C;  // +0x5C
};

class Messages {
public:
    static bool Send(void* param_1, GameMode* param_2);
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GameMode* guiSystem;  // +0x158
    __forceinline GameMode* GetGuiSystem() { return guiSystem; }
};

extern CClientExoApp* g_clientExoApp;

class GameModeController {
public:
    int pad0[0x74 / 4];
    GameMode* currentModeObject;  // +0x74
    bool HandleMessage_SelectNextCharacterMessage(void* msg);
};

// FUNCTION: 0x00640160
bool GameModeController::HandleMessage_SelectNextCharacterMessage(void* msg) {
    bool handled = Messages::Send(msg, currentModeObject);
    if (handled || currentModeObject == 0) {
        return handled;
    }
    return Messages::Send(msg, g_clientExoApp->GetGuiSystem());
}
