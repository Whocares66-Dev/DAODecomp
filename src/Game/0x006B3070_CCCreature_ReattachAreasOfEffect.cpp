#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "CCAreaOfEffectObject.h"
#include "MovementPath.h"

// FUNCTION: 0x006B3070
int CCCreature::ReattachAreasOfEffect(const Math::Vector4f* position, unsigned int areaId)
{
    CCArea* area = g_clientExoApp->GetAreaById(areaId);
    ECBase::ECDynArray<unsigned int> local(0);
    int result = 0;
    int hasTriggers = 0 < triggerSet.size();
    if (area == 0 || !static_cast<unsigned char>(IsActive()) || IsDead())
    {
        areaId = 0;
    }
    else
    {
        areaId = area->GetAreasOfEffectAffecting(*position, local);
        if (!IsInConversation())
        {
            for (unsigned int index = 0; index < ownedAreasOfEffect.size(); ++index)
            {
                CCAreaOfEffectObject* obj = (CCAreaOfEffectObject*)g_clientExoApp->GetAreaOfEffectObjectById(ownedAreasOfEffect[index]);
                if (obj != 0)
                {
                    obj->ReattachToOwner(area, position);
                    local.FindOrAppend(*(unsigned int*)ownedAreasOfEffect.At(index));
                }
            }
        }
    }
    if ((hasTriggers || areaId != 0) && UpdateTriggerSet(&local) == 1)
    {
        triggerSet = local;
        result = 1;
    }
    if (movementController.state == 0)
    {
        MovementPath* path = movementController.path;
        if (path != 0)
        {
            if (static_cast<unsigned char>(IsActive()))
                PlaceObstacle();
            else
                path->LiftObstacle();
        }
    }
    return result;
}
