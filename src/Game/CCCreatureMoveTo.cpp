#include "CCCreature.h"
#include "RootMotion.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <math.h>

// SAMEUNIT 0x00451990: Vector3::Magnitude's body (as in src/Core/Vector3.cpp),
// visible here as a COMDAT. Knowing the callee, VC8 keeps the float result of
// the first call in a plain float slot and folds the load of `current` into
// subps.
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// FUNCTION: 0x006BBB70
void CCCreature::MoveTo(float dt, Math::Vector4f *requested, RootMotion *rootMotion)
{
    Math::Vector4f current(position.x, position.y, position.z);
    if (!Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&current), reinterpret_cast<const Vector3 *>(requested)))
        return;

    MovementController &controller = movementController;
    if (!controller.driven && controller.state != 0 && controller.GetPathPointCount() > 0)
    {
        Math::Vector4f direction;
        Math::Vector4f currentDelta;
        direction.v = _mm_sub_ps(rootMotion->position.v, requested->v);
        currentDelta.v = _mm_sub_ps(rootMotion->position.v, current.v);
        float advance = Vector3::Magnitude(reinterpret_cast<const Vector3 &>(direction)) -
                        Vector3::Magnitude(reinterpret_cast<const Vector3 &>(currentDelta));

        if (advance > 0.0f)
        {
            direction.x = orientation.x;
            direction.y = orientation.y;
            direction.z = orientation.z;
            requested->v = current.v;
            controller.AdvanceAlongPath(GetArea(), advance, requested, &direction);
        }
        else
        {
            requested->v = current.v;
        }
    }
    UpdateController(dt, requested);
}
