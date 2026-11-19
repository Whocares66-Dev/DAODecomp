class GameModeExplore {
public:
    int pad0[0x2d];
    float unkB4;
    float unkB8;
    int GetTargetingStartObjectId();
    void SelectTarget(int objectId);
    bool HandleMessage_ActivateLinearTargetModeMessage(void* message);
};

// FUNCTION: 0x0070D650
bool GameModeExplore::HandleMessage_ActivateLinearTargetModeMessage(void* message)
{
    unkB8 = 0.0f;
    unkB4 = 0.0f;
    int id = GetTargetingStartObjectId();
    SelectTarget(id);
    return true;
}
