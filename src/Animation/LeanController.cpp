#include "LeanController.h"
#include <xmmintrin.h>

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
    _mm_store_ps((float *)&direction, *(__m128 *)&v);
    lean = 0.0f;
    decayStep = 0.0f;
    hasDirection = 0;
}

// From src/Animation/0x00A6E200_LeanController_Reset.cpp
// FUNCTION: 0x00A6E200
void LeanController::Reset()
{
    __declspec(align(16)) Math::Vector4f v(0.0f, 0.0f, 0.0f);
    _mm_store_ps((float *)&direction, *(__m128 *)&v);
    lean = 0.0f;
    decayStep = 0.0f;
    hasDirection = 0;
}
