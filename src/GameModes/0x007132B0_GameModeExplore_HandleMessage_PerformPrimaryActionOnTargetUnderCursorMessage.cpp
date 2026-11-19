class CClientExoApp {
public:
    void* GetObjectById(int id);
};

class GameModeExplore {
public:
    bool HandleMessage_PerformPrimaryActionOnTargetUnderCursorMessage(void* message);
    static int GetPrimaryActionKind(void* object);
    char PerformActionOnTarget(void* target, int kind, int flag);
    char pad0[0xcc];
    int cursorObject;
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007132B0
bool GameModeExplore::HandleMessage_PerformPrimaryActionOnTargetUnderCursorMessage(void* message)
{
    void* target = g_clientExoApp->GetObjectById(cursorObject);
    if (target != 0) {
        int kind = GetPrimaryActionKind(target);
        char r = PerformActionOnTarget(target, kind, 0);
        return r == 1;
    }
    return false;
}
