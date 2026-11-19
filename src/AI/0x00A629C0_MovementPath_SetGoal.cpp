#include <xmmintrin.h>

struct __declspec(align(16)) Vector4f {
    __m128 v;
    __forceinline Vector4f& operator=(const Vector4f& o) { v = o.v; return *this; }
};

class MovementPath {
public:
    int pad0[0xC];
    Vector4f goalPosition;
    Vector4f goalDirection;
    int goalAreaId;
    bool SetGoal(int areaId, const Vector4f* position, const Vector4f* direction);
};

// FUNCTION: 0x00A629C0
bool MovementPath::SetGoal(int areaId, const Vector4f* position, const Vector4f* direction)
{
    goalPosition = *position;
    goalDirection = *direction;
    goalAreaId = areaId;
    return true;
}
