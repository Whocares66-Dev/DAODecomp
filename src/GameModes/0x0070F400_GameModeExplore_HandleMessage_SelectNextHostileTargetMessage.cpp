#include "GameModeExplore.h"
// Candidate for 0x0070F400 GameModeExplore::HandleMessage_SelectNextHostileTargetMessage.

#include "TargetIterator.h"  // verified class header (tools/adopt.py)
#include "AreaObjectsIterator.h"  // verified class header (tools/adopt.py)
extern unsigned int g_selectedTarget;





// keeps its own GameModeExplore: C2065 'IsHostileTargetCandidate' : undeclared identifier

// FUNCTION: 0x0070F400
bool GameModeExplore::HandleMessage_SelectNextHostileTargetMessage(const ::SelectNextHostileTargetMessage& messageRef)
{
    void* message = (void*)&messageRef;
    AreaObjectsIterator it(g_selectedTarget, (void*)IsHostileTargetCandidate);
    int t = ((TargetIterator*)&it)->StepSortedTarget(1);
    SelectTarget(t);
    return true;
}
