#include <xmmintrin.h>
#include "LeanController.h"

// FUNCTION: 0x00A6DE80
LeanController::LeanController()
    : direction(0.0f, 0.0f, 0.0f)
{
    __declspec(align(16)) Math::Vector4f v(0.0f, 0.0f, 0.0f);
    _mm_store_ps((float*)&direction, *(__m128*)&v);
    lean = 0.0f;
    decayStep = 0.0f;
    hasDirection = 0;
}
