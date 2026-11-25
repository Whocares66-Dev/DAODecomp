#include "CCObject.h"
#include <dao_x87.h>
#include <xmmintrin.h>

// FUNCTION: 0x00699EB0
void CCObject::SetFacingAngle(float angle)
{
    __declspec(align(16)) float v[3];
    float s;
    float c;
    float rad = (float)(-angle * 0.017453279346227646);
    DAO_SinCos(rad, &c, &s);
    v[0] = c;
    v[1] = s;
    v[2] = 0.0f;
    SetOrientation((const __m128*)v);
}
