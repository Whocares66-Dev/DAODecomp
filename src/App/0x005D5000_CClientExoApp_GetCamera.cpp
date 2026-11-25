// Candidate for 0x005D5000 CClientExoApp::GetCamera.

#include "GameModeController.h"
#include "GameMode.h"


#include "CClientExoApp.h"


// FUNCTION: 0x005D5000
void* CClientExoApp::GetCamera()
{
    GameModeController* gmc = gameModeController;
    if (gmc != 0) {
        GameMode* mode = gmc->currentModeObject;
        if (mode != 0) {
            return mode->cameraRig;
        }
    }
    return 0;
}
