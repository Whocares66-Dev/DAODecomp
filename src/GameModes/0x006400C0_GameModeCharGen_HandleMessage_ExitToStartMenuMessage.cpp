// Candidate for 0x006400C0 GameModeCharGen::HandleMessage_ExitToStartMenuMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CClientExoApp.h"



class GameModeCharGen {
public:
    bool HandleMessage_ExitToStartMenuMessage(void* message);
};

// FUNCTION: 0x006400C0
bool GameModeCharGen::HandleMessage_ExitToStartMenuMessage(void* message)
{
    g_clientExoApp->ReturnToStartMenu(0);
    return true;
}
