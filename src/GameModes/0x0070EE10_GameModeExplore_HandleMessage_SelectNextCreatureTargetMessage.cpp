#include "AreaObjectsIterator.h"  // verified class header (tools/adopt.py)




extern unsigned int g_selectedTarget;

// keeps its own GameModeExplore: C2065 'IsCreatureTargetCandidate' : undeclared identifier
class GameModeExplore {
public:
    static bool IsCreatureTargetCandidate(void* object);
    void SelectTarget(int objectId);
    bool HandleMessage_SelectNextCreatureTargetMessage(void* message);
};

// FUNCTION: 0x0070EE10
bool GameModeExplore::HandleMessage_SelectNextCreatureTargetMessage(void* message)
{
    AreaObjectsIterator it(g_selectedTarget, IsCreatureTargetCandidate);
    int target = it.StepSortedTarget(1);
    SelectTarget(target);
    return true;
}
