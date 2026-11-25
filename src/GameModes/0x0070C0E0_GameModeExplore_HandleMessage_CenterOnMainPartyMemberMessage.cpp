// Candidate for 0x0070C0E0 GameModeExplore::HandleMessage_CenterOnMainPartyMemberMessage. Check: python tools/daocheck.py <this file>

class CameraControllerExplore {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void SnapToTarget();
};

class GameModeController {
public:
    int pad0[0x18];
    CameraControllerExplore* cameraController;
};

#include "CClientExoApp.h"



#include <GameModeExplore.h>

// FUNCTION: 0x0070C0E0
bool GameModeExplore::HandleMessage_CenterOnMainPartyMemberMessage(const ::CenterOnMainPartyMemberMessage& messageRef)
{
    void* message = (void*)&messageRef;
    CameraControllerExplore* cam = g_clientExoApp->gameModeController->cameraController;
    cam->SnapToTarget();
    return true;
}
