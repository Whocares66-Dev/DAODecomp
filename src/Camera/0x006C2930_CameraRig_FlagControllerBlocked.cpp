#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CameraRig.h"


#include "CClientExoApp.h"




// FUNCTION: 0x006C2930
void CameraRig::FlagControllerBlocked()
{
    CameraControllerExplore* pCVar1 = g_clientExoApp->gameModeController->cameraController;
    if (pCVar1 != 0) {
        pCVar1->blocked = 1;
    }
}
