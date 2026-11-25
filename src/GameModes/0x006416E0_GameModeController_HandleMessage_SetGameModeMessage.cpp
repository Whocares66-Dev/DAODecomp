#include "GameModeController.h"
// Candidate for 0x006416E0 GameModeController::HandleMessage_SetGameModeMessage. Check: python tools/daocheck.py <this file>

struct GameModeMessage {
    int unk0;
    int mode;  // +0x4
};


// FUNCTION: 0x006416E0
bool GameModeController::HandleMessage_SetGameModeMessage(const ::SetGameModeMessage& messageRef)
{
    int* msg = (int*)&messageRef;
    SetGameMode(msg[1], 0, 0);
    return true;
}
