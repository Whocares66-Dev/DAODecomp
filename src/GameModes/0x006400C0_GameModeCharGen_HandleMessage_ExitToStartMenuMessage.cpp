#include "GameModeCharGen.h"
// Candidate for 0x006400C0 GameModeCharGen::HandleMessage_ExitToStartMenuMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CClientExoApp.h"




// FUNCTION: 0x006400C0
bool GameModeCharGen::HandleMessage_ExitToStartMenuMessage(const ::ExitToStartMenuMessage& messageRef)
{
    void* message = (void*)&messageRef;
    g_clientExoApp->ReturnToStartMenu(0);
    return true;
}
