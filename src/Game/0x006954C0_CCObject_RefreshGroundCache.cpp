#include "CCArea.h"
#include "CCObject.h"
#include <xmmintrin.h>


__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};


// FUNCTION: 0x006954C0
void CCObject::RefreshGroundCache()
{
    if (!groundCacheValid) {
        Vec4f v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        _mm_store_ps((float*)&groundVector, _mm_load_ps((float*)&v));
        groundHeight = position.z;
        CCArea* area = GetArea();
        if (area != 0) {
            float h = area->GroundHeight(&position, 0, &groundVector);
            groundHeight = h;
            groundCacheValid = 1;
        }
    }
}
