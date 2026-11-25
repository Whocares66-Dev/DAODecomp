// Candidate for 0x006A3BC0 CCCreature::PlaceObstacle. Check: python tools/daocheck.py <this file>

#include "CCCreature.h"
#include "MovementPath.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x006A3BC0
void CCCreature::PlaceObstacle()
{
    if (!IsDead() && active != 0)
    {
        unsigned char flagB;
        if (movementController.state == 2)
            flagB = 1;
        else
        {
            flagB = 0;
            if (movementController.state == 1)
                flagB = 1;
        }
        Movement()->SetObstacle(&position, (void*)areaId, ghost != 0, flagB);
    }
}