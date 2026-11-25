// Candidate for 0x0070EF10 GameModeExplore::HandleMessage_TeleportPlayerMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <GameModeExplore.h>

// FUNCTION: 0x0070EF10
bool GameModeExplore::HandleMessage_TeleportPlayerMessage(const ::TeleportPlayerMessage& messageRef)
{
    void* message = (void*)&messageRef;
    TeleportPlayerToCursor();
    return true;
}
