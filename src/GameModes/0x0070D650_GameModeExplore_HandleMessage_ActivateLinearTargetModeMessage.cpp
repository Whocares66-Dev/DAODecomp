#include <GameModeExplore_view.h>

// FUNCTION: 0x0070D650
bool GameModeExplore::HandleMessage_ActivateLinearTargetModeMessage(void* message)
{
    unkB8 = 0.0f;
    unkB4 = 0.0f;
    int id = GetTargetingStartObjectId();
    SelectTarget(id);
    return true;
}
