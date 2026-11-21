// Candidate for 0x0070F500 GameModeExplore::HandleMessage_SelectNextUsableObjectMessage. Check: python tools/daocheck.py <this file>

#include "AreaObjectsIterator.h"  // verified class header (tools/adopt.py)
extern unsigned int g_selectedTarget;





// keeps its own GameModeExplore: C2065 'IsUsableObjectCandidate' : undeclared identifier
class GameModeExplore {
public:
    static bool IsUsableObjectCandidate(void* object);
    void SelectTarget(int objectId);
    bool HandleMessage_SelectNextUsableObjectMessage(void* message);
};

// FUNCTION: 0x0070F500
bool GameModeExplore::HandleMessage_SelectNextUsableObjectMessage(void* message)
{
    AreaObjectsIterator it(g_selectedTarget, IsUsableObjectCandidate);
    int target = it.StepSortedTarget(1);
    SelectTarget(target);
    return true;
}
