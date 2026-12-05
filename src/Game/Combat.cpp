#include <xmmintrin.h>
#include <intrin.h>
#include "Combat.h"
#include "Math/Vector3f.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "CCPlaceable.h"
#include "CCCombatData.h"
#include "Math/Vector3.h"

static __forceinline Math::Vector4f *MakeSideVector(Math::Vector4f &dir, Math::Vector4f &fwd)
{
    // The forward vector goes in the storage reserved for the normalized side vector.
    Vector3::Normalized(&fwd, &dir);
    const Vector3f &(*const unitZ)() = &Vector3f::UnitZ; // called out of line here, as in CProjectileCollision
    const float *u = &unitZ().x;
    dir.x = fwd.y * u[2] - fwd.z * u[1];
    dir.y = fwd.z * u[0] - fwd.x * u[2];
    dir.z = fwd.x * u[1] - fwd.y * u[0];
    return &dir;
}

#pragma intrinsic(_ReadWriteBarrier)

// From src/Game/0x0069F530_Combat_MergeAttackResults.cpp
// FUNCTION: 0x0069F530
int Combat::MergeAttackResults(int a, int b)
{
    int r = 0;
    if (a == 2)
        a = 1;
    if (b == 2)
        b = 1;
    else if (b == 0)
        r = a;
    if (b != 0)
    {
        if (a == 0)
            r = b;
        else
        {
            if (a == 1)
            {
                if (b == 1 || b == 3)
                    r = 1;
                else
                    _ReadWriteBarrier();
            }
            else if (a == 3)
            {
                if (b == 1)
                    r = 1;
                else if (b == 3)
                    r = a;
            }
            else if (a == 4)
                r = 1;
        }
    }
    return r;
}
