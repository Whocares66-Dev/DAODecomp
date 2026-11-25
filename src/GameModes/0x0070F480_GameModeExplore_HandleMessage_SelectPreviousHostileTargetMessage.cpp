#include "GameModeExplore.h"
#include "AreaObjectsIterator.h"  // verified class header (tools/adopt.py)




// keeps its own GameModeExplore: C2065 'IsHostileTargetCandidate' : undeclared identifier

extern unsigned int g_selectedTarget;

// FUNCTION: 0x0070F480
bool GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage(const ::SelectPreviousHostileTargetMessage& messageRef)
{
    void* message = (void*)&messageRef;
    AreaObjectsIterator it(g_selectedTarget, (void*)IsHostileTargetCandidate);
    int target = it.StepSortedTarget(-1);
    SelectTarget(target);
    return true;
}
