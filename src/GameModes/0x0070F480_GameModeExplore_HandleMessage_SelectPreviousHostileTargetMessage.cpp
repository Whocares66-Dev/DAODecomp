#include "AreaObjectsIterator.h"  // verified class header (tools/adopt.py)




// keeps its own GameModeExplore: C2065 'IsHostileTargetCandidate' : undeclared identifier
class GameModeExplore {
public:
    static bool IsHostileTargetCandidate(void* object);
    void SelectTarget(int objectId);
    bool HandleMessage_SelectPreviousHostileTargetMessage(void* message);
};

extern unsigned int g_selectedTarget;

// FUNCTION: 0x0070F480
bool GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage(void* message)
{
    AreaObjectsIterator it(g_selectedTarget, (void*)IsHostileTargetCandidate);
    int target = it.StepSortedTarget(-1);
    SelectTarget(target);
    return true;
}
