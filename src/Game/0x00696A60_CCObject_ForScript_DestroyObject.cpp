#include "SmartData/Attribute.h"
#include "CCObject.h"


class AIMaster {
public:
    void AddEventDeltaTime(int a, int b, int c, int d, int e, int f);
};

class CClientExoApp {
public:
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00696A60
void CCObject::ForScript_DestroyObject(int param_1)
{
    if (destroyRequested == 0) {
        destroyRequested = 1;
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, param_1, CGameObject_data.Get(), CGameObject_data.Get(), 0xb, 0);
    }
}
