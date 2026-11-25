#include "CClientExoApp.h"


#include <GameModeExplore_view.h>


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
