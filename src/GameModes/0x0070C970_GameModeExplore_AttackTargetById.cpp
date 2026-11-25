// Candidate for 0x0070C970 GameModeExplore::AttackTargetById.

#include "CClientExoApp.h"



#include <GameModeExplore_view.h>

// FUNCTION: 0x0070C970
int GameModeExplore::AttackTargetById(int id)
{
    void* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        return AttackTarget(creature);
    }
    return -1;
}
