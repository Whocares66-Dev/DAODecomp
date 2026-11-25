// Candidate for 0x00713350 GameModeExplore::HandleMessage_PerformDefaultActionOnTargetMessage.

#include "CClientExoApp.h"


// keeps its own GameModeExplore: DIFFERS 0x00713350 GameModeExplore::HandleMessage_PerformDefaultActionOnTargetMessage  (64 bytes, original 59)
class GameModeExplore {
public:
    bool HandleMessage_PerformDefaultActionOnTargetMessage(void* message);
    static int GetPrimaryActionKind(void* object);
    bool PerformActionOnTarget(void* target, int kind, int flag);
};

extern int g_selectedTarget;

// FUNCTION: 0x00713350
bool GameModeExplore::HandleMessage_PerformDefaultActionOnTargetMessage(void* message)
{
    void* target = g_clientExoApp->GetObjectById(g_selectedTarget);
    if (target != 0) {
        int kind = GetPrimaryActionKind(target);
        return PerformActionOnTarget(target, kind, 0);
    }
    return true;
}
