// Candidate for 0x006A8EE0 CCCreature::MeleeRingSpot.

#include "CCCreature.h"
#include "MeleeRing.h"  // verified class header (tools/adopt.py)
#include "MeleeRings.h"

#include "MovementPath.h"  // verified class header (tools/adopt.py)
#include "CClientExoApp.h"




// FUNCTION: 0x006A8EE0
unsigned char CCCreature::MeleeRingSpot(unsigned int attackerId, Math::Vector4f* out, float space, bool claim, int flag)
{
    unsigned char lifted = 0;
    unsigned char result = 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(attackerId);
    if (creature != 0)
    {
        float offset = reinterpret_cast<MeleeRing*>(creature->meleeRings.At(0))->offset;
        lifted = creature->Movement()->parameters->stamped;
        if (lifted)
        {
            MovementPath* path = creature->Movement();
            path->LiftObstacle();
        }
        unsigned int area = creature->areaId;
        result = meleeRings.ClaimNearest(out, attackerId, (void*)area, &creature->position, creature->PersonalSpace(), offset, claim);
        if (lifted)
        {
            creature->PlaceObstacle();
        }
    }
    return result;
}
