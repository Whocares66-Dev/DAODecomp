// Candidate for 0x0070BD90 GameModeExplore::HandleMessage_CameraZoomOutMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
    void AddWheelZoomOut();
};

class GameModeController {
public:
    int pad0[0x18];
    CameraControllerBase* cameraController;
};

#include "CClientExoApp.h"



#include <GameModeExplore.h>

// FUNCTION: 0x0070BD90
bool GameModeExplore::HandleMessage_CameraZoomOutMessage(const ::CameraZoomOutMessage& messageRef)
{
    void* message = (void*)&messageRef;
    g_clientExoApp->gameModeController->cameraController->AddWheelZoomOut();
    return true;
}
