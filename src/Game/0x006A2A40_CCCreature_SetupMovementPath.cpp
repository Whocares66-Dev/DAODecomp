#include "CCCreature.h"
#include "MovementPath.h"
#include "CAppearance.h"

// FUNCTION: 0x006A2A40
void CCCreature::SetupMovementPath()
{
    MovementPath* path = Movement();
    if (path != 0)
    {
        double r = appearance->radius * 0.6000000238418579;
        if (r < 0.10000000149011612)
            r = 0.10000000149011612;
        float fVar1 = (float)r;
        path->SetRadius(fVar1, areaId);
        float h = GetHeight(false);
        path->parameters->height = h;
        path->parameters->modelLodLevel = GetModelLodLevel();
        path->parameters->moverId = CGameObject_data.Get();
    }
}