#include "CAppearance.h"
#include "CCCreature.h"
#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

#include "GdaTables.h"

// FUNCTION: 0x006A3780
int CCCreature::FindDeathblowSyncPlacement(CCCreature* target)
{
    static float s_deathblowSyncMaxDistance;
    struct { int chosen; float best; int row; } state;
    state.chosen = 0;
    state.row = 0;
    if (target->appearance != 0)
        state.row = target->appearance->appearanceType;
    state.best = 65505.0f;
    for (unsigned n = 0; n < 5; ++n) {
        int i = n + 1;
        struct { float angTgt, dist, pct; } placement;
        if (!GdaTables::GetSyncPlacement(i + 0x75, state.row, &placement.pct, &placement.pct, &placement.angTgt, &placement.dist))
            return state.chosen;
        struct { Math::Vector4f off, scaled; } vectors;
        __declspec(align(16)) Vector3 rot;
        Quaternion q = Quaternion::FromYawPitchRoll(-placement.angTgt, 0.0f, 0.0f);
        Quaternion::RotateVector(&rot, &q, (Vector3*)&target->orientation);
        vectors.scaled.x = placement.dist * rot.x;
        vectors.scaled.y = rot.y * placement.dist;
        vectors.scaled.z = placement.dist * rot.z;

        vectors.off.v = _mm_sub_ps(_mm_add_ps(target->position.v, vectors.scaled.v), position.v);
        float d = vectors.off.x * vectors.off.x + vectors.off.y * vectors.off.y + vectors.off.z * vectors.off.z;
        if (d < (float)(s_deathblowSyncMaxDistance * s_deathblowSyncMaxDistance) && state.best > d) {
            state.best = d;
            state.chosen = i;
            double a = PersonalSpace();
            double b = PersonalSpace();
            float prod = (float)(b * a);
            if (d < prod)
                break;
        }
    }
    return state.chosen;
}

