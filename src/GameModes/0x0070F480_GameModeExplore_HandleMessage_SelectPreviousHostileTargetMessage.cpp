class TargetIterator {
public:
    TargetIterator(unsigned int searcher);
    virtual ~TargetIterator();
    virtual bool IsCandidate(void* object) = 0;
    virtual void CollectCandidates(void* outObjects) = 0;
    int unk4;
    int StepSortedTarget(int step);
};

class AreaObjectsIterator : public TargetIterator {
public:
    AreaObjectsIterator(unsigned int referenceId, void* filter);
    virtual ~AreaObjectsIterator();
    virtual bool IsCandidate(void* object);
    virtual void CollectCandidates(void* outObjects);
    void* filter;
};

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
