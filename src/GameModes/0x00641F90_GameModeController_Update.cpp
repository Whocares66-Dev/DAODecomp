#include "ClientAIMaster.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "Math/SineFade.h"
#include "GameModeController.h"
#include "Stub.h"

#include "GameMode.h"




extern CClientExoApp* g_clientExoApp;




// FUNCTION: 0x00641F90
void GameModeController::Update(float dt)
{
    ((Stub*)this)->NoOp();
    SwitchMode();
    GameMode* mode = currentModeObject;
    if (mode != 0) {
        if (mode->RunsWorld()) {
            ClientAIMaster* ai = g_clientExoApp->clientAIMaster;
            if (ai != 0) {
                ai->Update();
                g_clientExoApp->aiMaster->UpdateObjects();
            }
        }
    }
    mode = currentModeObject;
    if (mode != 0) {
        mode->Update(dt);
    }
    roofFade.Advance(dt);
    roofFadeValueCopy = roofFade.current;
}
