// Candidate for 0x00713300 GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage.

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    bool HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage(void* message);
    static int GetSecondaryActionKind(void* object);
    char PerformActionOnTarget(void* target, int kind, int flag);
    int pad0[0x33];
    unsigned int cursorObject;
};

// FUNCTION: 0x00713300
bool GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage(void* message)
{
    void* object = g_clientExoApp->GetObjectById(cursorObject);
    if (object != 0) {
        int kind = GameModeExplore::GetSecondaryActionKind(object);
        char r = PerformActionOnTarget(object, kind, 1);
        return r == 1;
    }
    return false;
}
