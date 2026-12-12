#include "PCH/AnimationPCH.h"
#include "LeanController.h"
#include "Math/Vector3f.h"
#include "dao_vc8_intrin.h"
#include <math.h>

// From src/Animation/0x00A6DDB0_LeanController_LeanController.cpp
// FUNCTION: 0x00A6DDB0
LeanController::~LeanController()
{
}

// From src/Animation/0x00A6DDC0_LeanController_Decay.cpp
// FUNCTION: 0x00A6DDC0
float LeanController::Decay(unsigned int dtMs)
{
    if (lean == 0.0f)
    {
        goto done;
    }
    if (decayStep == 0.0f)
    {
        decayStep = (float)dtMs / 1000.0;
    }
    else
    {
        decayStep =
            ((float)dtMs * 0.05000000074505806 < decayStep * 1.5) ? (float)dtMs * 0.05000000074505806 : decayStep * 1.5;
    }
    if (lean < 0.0f)
    {
        lean = (0.0f < decayStep + lean) ? 0.0f : decayStep + lean;
    }
    else if (lean > 0.0f)
    {
        lean = (lean - decayStep < 0.0f) ? 0.0f : lean - decayStep;
    }
done:
    return lean;
}

// From src/Animation/0x00A6DE80_LeanController_LeanController.cpp
// FUNCTION: 0x00A6DE80
LeanController::LeanController() : direction(0.0f, 0.0f, 0.0f)
{
    __declspec(align(16)) Math::Vector4f v(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&direction.x, v.v);
    lean = 0.0f;
    decayStep = 0.0f;
    hasDirection = 0;
}

#define LEAN_MIN(a, b) ((a) < (b) ? (a) : (b))
#define LEAN_MAX(a, b) ((a) > (b) ? (a) : (b))
static __forceinline float ClampLean(float value, float minimum, float maximum)
{
    return LEAN_MAX(minimum, LEAN_MIN(maximum, value));
}

static inline float DotDirection(const Math::Vector4f &heading, const Math::Vector4f &direction)
{
    // Preserve VC8's x87 component load order.
    const volatile float &directionX = direction.x;
    return float(directionX * heading.x + direction.y * heading.y + direction.z * heading.z);
}

static inline __m128 CrossDirection(const Math::Vector4f &direction, const Math::Vector4f &heading)
{
    Math::Vector4f cross;
    const volatile float &directionY = direction.y;
    cross.x = directionY * heading.z - static_cast<const volatile float &>(direction.z) * heading.y;
    cross.y = static_cast<const volatile float &>(direction.z) * heading.x - direction.x * heading.z;
    cross.z = direction.x * heading.y - directionY * heading.x;
    return cross.v;
}

// FUNCTION: 0x00A6DEC0 LeanController::`scalar deleting destructor'

// FUNCTION: 0x00A6DEE0
float LeanController::Update(unsigned int dtMs, void *headingData)
{
    const Math::Vector4f *heading = static_cast<const Math::Vector4f *>(headingData);
    if (direction.x == 0.0f && direction.y == 0.0f && direction.z == 0.0f)
    {
        direction.v = heading->v;
        hasDirection = 1;
        return 0.0f;
    }
    float dot = DotDirection(*heading, direction);
    dot = ClampLean(dot, -1.0f, 1.0f);
    float angle = acosf(dot);
    float milliradians = (float)(angle * 1000.0);
    float wholeMilliradians = (float)floor((double)milliradians);
    if (wholeMilliradians == 0.0f)
    {
        direction.v = heading->v;
        return 0.0f;
    }
    float elapsedMs = (float)dtMs;
    float elapsedSeconds = (float)(elapsedMs / 1000.0);
    float targetLean = (float)(angle / (elapsedSeconds * 1.5707951784133911));
    targetLean = ClampLean(targetLean, 0.0f, 1.0f);
    Math::Vector4f cross;
    cross.v = CrossDirection(direction, *heading);
    if (cross.z > 0.0f)
    {
        targetLean = -targetLean;
    }
    direction.v = heading->v;
    _ReadWriteBarrier();
    if (lean != targetLean)
    {
        if (decayStep == 0.0f)
        {
            decayStep = elapsedSeconds;
        }
        else
        {
            if (((lean > 0.0f) && (targetLean < 0.0f)) || ((lean < 0.0f) && (targetLean > 0.0f)))
            {
                decayStep = LEAN_MAX(elapsedMs * 0.05f, decayStep * 1.5f);
            }
            else
            {
                decayStep = LEAN_MIN(elapsedMs * 0.002f, decayStep * 1.5f);
            }
        }
        if (lean <= targetLean)
        {
            lean = LEAN_MIN(targetLean, decayStep + lean);
        }
        else if (lean > targetLean)
        {
            lean = LEAN_MAX(targetLean, lean - decayStep);
        }
    }
    else
    {
        decayStep = 0.0f;
    }
    return lean;
}

#undef LEAN_MIN
#undef LEAN_MAX

// From src/Animation/0x00A6E200_LeanController_Reset.cpp
// FUNCTION: 0x00A6E200
void LeanController::Reset()
{
    __declspec(align(16)) Math::Vector4f v(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&direction.x, v.v);
    lean = 0.0f;
    decayStep = 0.0f;
    hasDirection = 0;
}
