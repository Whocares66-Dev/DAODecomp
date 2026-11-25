#include "CCParty.h"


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
    virtual bool SnapToTarget();
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerExplore* cameraController;
};

#include "CClientExoApp.h"



#include <GameModeExplore.h>

// FUNCTION: 0x0070C100
bool GameModeExplore::HandleMessage_CenterOnObjectUnderCursorMessage(const ::CenterOnObjectUnderCursorMessage& messageRef)
{
    void* message = (void*)&messageRef;
    unsigned int id = cursorObject;
    g_clientExoApp->GetParty()->Select(id, false);
    CameraControllerExplore* cam = g_clientExoApp->gameModeController->cameraController;
    cam->SnapToTarget();
    return true;
}
