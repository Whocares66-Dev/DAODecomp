class CClientExoApp {
public:
    void* GetObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;
extern int g_selectedTarget;

class GameModeExplore {
public:
    static int GetSecondaryActionKind(void* object);
    int PerformActionOnTarget(void* target, int kind, int flag);
    bool HandleMessage_PerformSecondaryActionOnTargetMessage(void* message);
    int pad0[16];
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
};

// FUNCTION: 0x00713390
bool GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetMessage(void* message)
{
    void* object = g_clientExoApp->GetObjectById(g_selectedTarget);
    if (object != 0) {
        int kind = GameModeExplore::GetSecondaryActionKind(object);
        PerformActionOnTarget(object, kind, 1);
    }
    return true;
}
