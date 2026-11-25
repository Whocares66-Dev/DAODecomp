// Candidate for 0x0070BD70 GameModeExplore::HandleMessage_CameraZoomInMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
    void AddWheelZoomIn();
};

class GameModeController {
public:
    int pad0[0x60 / 4];
    CameraControllerBase* cameraController;
};

#include "CClientExoApp.h"



#include <GameModeExplore.h>

// FUNCTION: 0x0070BD70
bool GameModeExplore::HandleMessage_CameraZoomInMessage(const ::CameraZoomInMessage& messageRef)
{
    void* message = (void*)&messageRef;
    g_clientExoApp->gameModeController->cameraController->AddWheelZoomIn();
    return true;
}
