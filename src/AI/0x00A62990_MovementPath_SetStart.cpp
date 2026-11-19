#include <xmmintrin.h>

struct Vector4f {
    __m128 v;
    Vector4f& operator=(const Vector4f& o) { v = o.v; return *this; }
};

class MovementPath {
public:
    int pad0[0x18];
    Vector4f startPosition;
    Vector4f startFacing;
    int startAreaId;
    bool SetStart(int areaId, const Vector4f& pos, const Vector4f& facing);
};

// FUNCTION: 0x00A62990
bool MovementPath::SetStart(int areaId, const Vector4f& pos, const Vector4f& facing)
{
    startPosition = pos;
    startFacing = facing;
    startAreaId = areaId;
    return true;
}
