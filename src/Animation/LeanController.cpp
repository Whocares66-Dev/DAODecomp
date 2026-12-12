#include "PCH/AnimationPCH.h"
#include "LeanController.h"
#include "dao_vc8_intrin.h"
#include <math.h>
#include <stdlib.h>

// FUNCTION: 0x00A6DDB0
LeanController::~LeanController()
{
}

// FUNCTION: 0x00A6DDC0
float LeanController::Decay(unsigned int dtMs)
{
    if (lean != 0.0f)
    {
        if (decayStep == 0.0f)
        {
            decayStep = static_cast<float>(dtMs) / 1000.0;
        }
        else
        {
            decayStep = __min(static_cast<float>(dtMs) * static_cast<double>(0.05f), decayStep * 1.5);
        }
        if (lean < 0.0f)
        {
            lean = __min(0.0f, decayStep + lean);
        }
        else if (lean > 0.0f)
        {
            lean = __max(0.0f, lean - decayStep);
        }
    }
    return lean;
}

// FUNCTION: 0x00A6DE80
LeanController::LeanController() : direction(0.0f, 0.0f, 0.0f)
{
    Math::Vector4f v(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&direction.x, v.v);
    lean = 0.0f;
    decayStep = 0.0f;
    hasDirection = 0;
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
    dot = __max(-1.0f, __min(1.0f, dot));
    float angle = acosf(dot);
    float milliradians = static_cast<float>(angle * 1000.0);
    float wholeMilliradians = static_cast<float>(floor(static_cast<double>(milliradians)));
    if (wholeMilliradians == 0.0f)
    {
        direction.v = heading->v;
        return 0.0f;
    }
    float elapsedMs = static_cast<float>(dtMs);
    float elapsedSeconds = static_cast<float>(elapsedMs / 1000.0);
    float targetLean = static_cast<float>(angle / (elapsedSeconds * 1.5707951784133911));
    targetLean = __max(0.0f, __min(1.0f, targetLean));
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
                decayStep = __max(elapsedMs * 0.05f, decayStep * 1.5f);
            }
            else
            {
                decayStep = __min(elapsedMs * 0.002f, decayStep * 1.5f);
            }
        }
        if (lean <= targetLean)
        {
            lean = __min(targetLean, decayStep + lean);
        }
        else if (lean > targetLean)
        {
            lean = __max(targetLean, lean - decayStep);
        }
    }
    else
    {
        decayStep = 0.0f;
    }
    return lean;
}

// FUNCTION: 0x00A6E200
void LeanController::Reset()
{
    Math::Vector4f v(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&direction.x, v.v);
    lean = 0.0f;
    decayStep = 0.0f;
    hasDirection = 0;
}
