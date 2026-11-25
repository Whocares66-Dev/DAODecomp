#include <xmmintrin.h>

#include "CCObject.h"

// FUNCTION: 0x00694CE0
void CCObject::SetOrientation(const __m128* v)
{
    _mm_store_ps((float*)&orientation, *(const __m128*)v);
    OnOrientationChanged();
}
