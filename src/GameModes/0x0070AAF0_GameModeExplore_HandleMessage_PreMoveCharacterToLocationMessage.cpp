// Candidate for 0x0070AAF0 GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#define DAOH_STATIC_s_movePressed bool
#include <GameModeExplore.h>

bool GameModeExplore::s_movePressed;

// FUNCTION: 0x0070AAF0
bool GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage(const ::PreMoveCharacterToLocationMessage& messageRef)
{
    void* message = (void*)&messageRef;
    return s_movePressed = true;
}
