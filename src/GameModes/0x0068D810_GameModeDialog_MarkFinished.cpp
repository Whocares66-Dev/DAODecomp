#include "GameModeDialog.h"
#include "CCObject.h"



// FUNCTION: 0x0068D810
void GameModeDialog::MarkFinished()
{
    CCObject* cam = (CCObject*)GetCameraPartner();
    if (cam != 0) {
        cam->SetFade(1.0f, false);
    }
    finished = true;
}
