#include "CCObject.h"
namespace SmartData {
}

#include "AIMaster.h"
#include "CClientExoApp.h"


extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00696A60
void CCObject::ForScript_DestroyObject(int param_1)
{
    if (destroyRequested == 0) {
        destroyRequested = 1;
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, param_1, CGameObject_data.Get(), CGameObject_data.Get(), 0xb, 0);
    }
}
