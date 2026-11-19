// Candidate for 0x0070F400 GameModeExplore::HandleMessage_SelectNextHostileTargetMessage.

extern unsigned int g_selectedTarget;

class TargetIterator {
public:
    int StepSortedTarget(int step);
};

class AreaObjectsIterator {
public:
    AreaObjectsIterator(unsigned int referenceId, void* filter);
    ~AreaObjectsIterator();
    int pad0[3];
};

// keeps its own GameModeExplore: C2065 'IsHostileTargetCandidate' : undeclared identifier
class GameModeExplore {
public:
    static bool IsHostileTargetCandidate(void* object);
    void SelectTarget(int objectId);
    bool HandleMessage_SelectNextHostileTargetMessage(void* message);
};

// FUNCTION: 0x0070F400
bool GameModeExplore::HandleMessage_SelectNextHostileTargetMessage(void* message)
{
    AreaObjectsIterator it(g_selectedTarget, (void*)IsHostileTargetCandidate);
    int t = ((TargetIterator*)&it)->StepSortedTarget(1);
    SelectTarget(t);
    return true;
}
