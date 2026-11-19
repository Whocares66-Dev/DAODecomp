class Stub {
public:
    bool GetByte_0xC(int flag);
};

class CClientExoApp {
public:
    char pad0[0xd8];
    Stub stubAt_d8;
    void SetPaused(bool paused);
};

extern CClientExoApp* g_clientExoApp;

class GameModeController {
public:
    bool HandleMessage_UserTogglePauseMessage(void* msg);
};

// FUNCTION: 0x006403C0
bool GameModeController::HandleMessage_UserTogglePauseMessage(void* msg) {
    CClientExoApp* app = g_clientExoApp;
    bool paused = app->stubAt_d8.GetByte_0xC(1);
    app->SetPaused(!paused);
    return true;
}
