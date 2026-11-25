// Candidate for 0x0070B9B0 GameModeExplore::HandleMessage_FocusCameraOnObject. Check: python tools/daocheck.py <this file>

class CameraControllerBase {
public:
    void SetTarget(void* target);
};

class GameModeController {
public:
    int pad0[24];
    CameraControllerBase* cameraController;
};

#include "CClientExoApp.h"



struct FocusCameraOnObjectMessage {
    int unk0;
    void* target;
};

#include <GameModeExplore.h>

// FUNCTION: 0x0070B9B0
bool GameModeExplore::HandleMessage_FocusCameraOnObject(const ::FocusCameraOnObject& messageRef)
{
    FocusCameraOnObjectMessage* message = (FocusCameraOnObjectMessage*)&messageRef;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0 && gmc->cameraController != 0) {
        gmc->cameraController->SetTarget(message->target);
    }
    return true;
}
