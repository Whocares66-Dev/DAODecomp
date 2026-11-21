// Candidate for 0x0070F580 GameModeExplore::HandleMessage_SelectPreviousUsableObjectMessage.

#include "TargetIterator.h"  // verified class header (tools/adopt.py)
extern unsigned int g_selectedTarget;

class AreaObjectsIterator {
public:
    AreaObjectsIterator(unsigned int referenceId, bool (*filter)(void*));
    ~AreaObjectsIterator();
    int unk0[3];
};



// keeps its own GameModeExplore: C2039 'IsUsableObjectCandidate' : is not a member of 'GameModeExplore'
class GameModeExplore {
public:
    static bool IsUsableObjectCandidate(void* object);
    void SelectTarget(int objectId);
    bool HandleMessage_SelectPreviousUsableObjectMessage(void* message);
};

// FUNCTION: 0x0070F580
bool GameModeExplore::HandleMessage_SelectPreviousUsableObjectMessage(void* message)
{
    AreaObjectsIterator it(g_selectedTarget, &GameModeExplore::IsUsableObjectCandidate);
    int id = ((TargetIterator*)&it)->StepSortedTarget(-1);
    SelectTarget(id);
    return true;
}
