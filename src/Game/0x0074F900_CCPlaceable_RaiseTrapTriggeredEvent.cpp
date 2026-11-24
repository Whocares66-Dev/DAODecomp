#include <CCPlaceable.h>

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    unsigned int type;
    unsigned int creator;
    char pad1[0x50 - 0x28];
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0074F900
void CCPlaceable::RaiseTrapTriggeredEvent(unsigned int objectId, void* position)
{
    UnstampTrapPatch();
    CScriptEvent* ev = new CScriptEvent();
    if (ev) {
        ev->type = 0x10;
        ev->creator = CGameObject_data.Get();
        ev->SetObject(0, objectId);
        ev->SetVector(0, position);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10, (int)ev);
    }
}
