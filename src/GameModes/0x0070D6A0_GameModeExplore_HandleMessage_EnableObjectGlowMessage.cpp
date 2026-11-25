#include "GameModeExplore.h"
// Candidate for 0x0070D6A0 GameModeExplore::HandleMessage_EnableObjectGlowMessage.

extern unsigned char g_objectGlowEnabled;

// keeps its own GameModeExplore: C3861 'RefreshObjectGlow': identifier not found

// FUNCTION: 0x0070D6A0
bool GameModeExplore::HandleMessage_EnableObjectGlowMessage(const ::EnableObjectGlowMessage& messageRef)
{
    void* message = (void*)&messageRef;
    g_objectGlowEnabled = 1;
    RefreshObjectGlow();
    return true;
}
