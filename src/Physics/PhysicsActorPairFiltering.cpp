#include "PCH/PhysicsPCH.h"
#include "Physics/PhysicsActorPairFiltering.h"

// From
// src/Physics/0x00821A40_Physics_PhysicsActorPairFiltering_onActorPairs.cpp
namespace Physics
{
// FUNCTION: 0x00821A40
void PhysicsActorPairFiltering::onActorPairs(NxActorPairFilter *pairs, NxU32 count)
{
    static const unsigned short s_collidingGroups[3] = {4, 1, 6};
    if ((unsigned int)count <= 0)
        return;
    {
        int *p = (int *)pairs + 1;
        int n = count;
        do
        {
            NxActorGroup a = ((NxActor *)p[-1])->getGroup();
            NxActorGroup b = ((NxActor *)p[0])->getGroup();
            unsigned int i = 0;
            do
            {
                if (((a == s_collidingGroups[i]) || (b == s_collidingGroups[i])) && (a != 3) && (b != 3))
                    break;
                i = i + 1;
            } while (i < 3);
            if (i == 3)
                *((unsigned char *)p + 4) = 1;
            p += 3;
            n = n - 1;
        } while (n != 0);
    }
}

} // namespace Physics

Physics::PhysicsActorPairFiltering *CreatePhysicsActorPairFilteringForVerification()
{
    return new Physics::PhysicsActorPairFiltering;
}
