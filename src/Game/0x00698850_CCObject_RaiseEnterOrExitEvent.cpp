#include "CCObject.h"
#include "CCArea.h"
#include "CScriptEvent.h"
#include "CClientExoApp.h"
#include "AIMaster.h"

// FUNCTION: 0x00698850
void CCObject::RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void* otherObject, unsigned char runNow)
{
    CCArea* area = GetArea();
    if (area == 0 || area->loadedFromSave == 0)
    {
        unsigned int obj = CGameObject_data.Get();
        int key = enter ? 8 : 9;
        if (IsEventEnabled(key) == 1)
        {
            CScriptEvent* ev = new CScriptEvent();
            ev->type = key;
            ev->creator = a;
            ev->target = b;
            ev->SetInteger(0, (int)otherObject);
            ev->SetObject(0, obj);
            if (!runNow)
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, b, obj, 10, (int)ev);
            else
                EventHandler(10, b, ev, 0, 0);
        }
    }
}
