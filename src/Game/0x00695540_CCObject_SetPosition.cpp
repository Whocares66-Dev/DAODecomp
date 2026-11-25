#include "CCObject.h"
#include "Math/Vector3.h"
#include <xmmintrin.h>

// FUNCTION: 0x00695540
void CCObject::SetPosition(const Math::Vector4f* pos, bool force)
{
    if (!force) {
        if (!Vector3::NotEquals((const Vector3*)pos, (const Vector3*)&position)) return;
    }
    Math::Vector4f old(position.x, position.y, position.z);
    __m128 v = pos->v;
    _mm_store_ps(&position.x, v);
    groundCacheValid = 0;
    OnPositionChanged(&old, 0);
}