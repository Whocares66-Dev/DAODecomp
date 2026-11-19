class CClientExoApp {
public:
    void* GetObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;
extern int g_selectedTarget;

#include <GameModeExplore.h>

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
