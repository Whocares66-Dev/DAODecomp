// Candidate for 0x0070D680 GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <GameModeExplore.h>

// FUNCTION: 0x0070D680
bool GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage(const ::ActivateAnalogTargetModeMessage& messageRef)
{
    void* message = (void*)&messageRef;
    SelectTarget(GetTargetingStartObjectId());
    return true;
}
