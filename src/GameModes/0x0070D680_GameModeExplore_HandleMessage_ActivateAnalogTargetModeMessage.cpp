// Candidate for 0x0070D680 GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeExplore {
public:
    int GetTargetingStartObjectId();
    void SelectTarget(int objectId);
    bool HandleMessage_ActivateAnalogTargetModeMessage(void* message);
};

// FUNCTION: 0x0070D680
bool GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage(void* message)
{
    SelectTarget(GetTargetingStartObjectId());
    return true;
}
