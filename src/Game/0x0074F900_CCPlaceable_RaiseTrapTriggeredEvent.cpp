#include "CScriptEvent.h"
#include <CCPlaceable.h>

#include "AIMaster.h"
#include "CClientExoApp.h"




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
        ev->SetVector(0, (Math::Vector4f *)position);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10, (int)ev);
    }
}
