#include "CClientExoApp.h"


extern int g_selectedTarget;

#include <GameModeExplore_view.h>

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
