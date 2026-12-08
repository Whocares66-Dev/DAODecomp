// The original translation unit of the object 0x007E96B0..0x007E9840 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "CPhysicsTriggerReport.h"
#include "CCPlaceable.h"
#include "CCObject.h"
#include "CClientExoApp.h"

class NxActor;

namespace Physics
{
unsigned int __cdecl GetActorObjectId(NxActor *actor);

CCObject *__cdecl GetControllerUser(NxActor *actor);

} // namespace Physics

// From src/Physics/0x007E96B0_CPhysicsTriggerReport_OnTrigger.cpp
// FUNCTION: 0x007E96B0
void CPhysicsTriggerReport::OnTrigger(Physics::TriggerEventObjImp *a, unsigned int flags, Physics::TriggerEventObjImp *b, unsigned int c,
                                      unsigned int d)
{
    unsigned char fl = flags;
    unsigned char cc = c;
    if ((fl & 0x10) != 0 && (cc & 4) != 0)
    {
        if (d & 1)
        {
            a->ReadShape();
            b->ReadShape();
            CClientExoApp *app = g_clientExoApp;
            unsigned int oid = Physics::GetActorObjectId(b->actor);
            CCPlaceable *pl = app->GetPlaceableById(oid);
            if (pl != 0)
            {
                CCObject *pv = Physics::GetControllerUser(a->actor);
                if (pv != 0)
                {
                    pl->RaiseTrapTriggeredEvent(pv->CGameObject_data.Get(),
                                                &b->linearVelocity);
                }
            }
            return;
        }
        else if (d & 2)
        {
            a->ReadShape();
            b->ReadShape();
            CCObject *pv = Physics::GetControllerUser(a->actor);
            if (pv != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                CCPlaceable *pl = app->GetPlaceableById(Physics::GetActorObjectId(b->actor));
                if (pl != 0 && pl->baseType == 1 && pl->doorMoving == 0)
                {
                    pv->OnPositionChanged(&pv->position, 1);
                }
            }
            return;
        }
        return;
    }
    else
    {
        if ((flags & 4) == 0)
            return;
        if ((c & 0x10) == 0)
            return;
        if ((d & 1) == 0)
            return;
        a->ReadShape();
        b->ReadShape();
        CClientExoApp *app = g_clientExoApp;
        CCPlaceable *pl = app->GetPlaceableById(Physics::GetActorObjectId(a->actor));
        if (pl == 0)
            return;
        if (b->actor == 0)
            return;
        CCObject *pv = Physics::GetControllerUser(b->actor);
        if (pv == 0)
            return;
        unsigned int id = pv->CGameObject_data.Get();
        pl->RaisePlaceableCollisionEvent(id);
    }
}
