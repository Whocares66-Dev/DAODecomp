// Candidate for 0x0070EE90 GameModeExplore::HandleMessage_SelectPreviousCreatureTargetMessage.

class TargetIterator {
public:
    int StepSortedTarget(int step);
    int unk0;
    int unk4;
    int unk8;
};

class AreaObjectsIterator : public TargetIterator {
public:
    AreaObjectsIterator(unsigned int referenceId, void* filter);
    ~AreaObjectsIterator();
};

extern unsigned int g_selectedTarget;
// keeps its own GameModeExplore: C2065 'IsCreatureTargetCandidate' : undeclared identifier
class GameModeExplore {
public:
    static bool IsCreatureTargetCandidate(void* object);
    void SelectTarget(int objectId);
    bool HandleMessage_SelectPreviousCreatureTargetMessage(void* message);
};

// FUNCTION: 0x0070EE90
bool GameModeExplore::HandleMessage_SelectPreviousCreatureTargetMessage(void* message)
{
    AreaObjectsIterator it(g_selectedTarget, IsCreatureTargetCandidate);
    int id = it.StepSortedTarget(-1);
    SelectTarget(id);
    return true;
}
