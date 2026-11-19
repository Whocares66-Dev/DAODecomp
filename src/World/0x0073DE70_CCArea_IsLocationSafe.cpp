#include <xmmintrin.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class MovementPathParams {
public:
    int pad0;
    float radius;
};

class MovementPath {
public:
    char pad0[0x10];
    MovementPathParams* parameters;
    bool IsFree(void* position, int areaId, int flagA, int flagB);
};

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

class CCArea {
public:
    char pad0[4];
    SmartData::Attribute attr4;
    bool IsSegmentClearExceptMover(void* from, void* to, void* controller, bool excludeCreatures);
    bool IsSegmentClearOfCreatures(float x0, float y0, float x1, float y1, void* mover, int limitToStartRadii, int testPushAside, void* outBlockerId, int testWalkTarget);
    int IsLocationSafe(Vec4f* param_1, MovementPath* param_2, bool param_3);
};

// FUNCTION: 0x0073DE70
int CCArea::IsLocationSafe(Vec4f* param_1, MovementPath* param_2, bool param_3)
{
    int areaId = attr4.Get();
    if (param_2->IsFree(param_1, areaId, 0, 0)) {
        float r = param_2->parameters->radius;
        Vec4f hi;
        Vec4f lo;
        hi.x = -r;
        hi.y = -r;
        hi.z = 0.0f;
        *(__m128*)&lo = _mm_add_ps(*(__m128*)param_1, *(__m128*)&hi);
        hi.x = r;
        hi.y = r;
        hi.z = r + r;
        *(__m128*)&hi = _mm_add_ps(*(__m128*)param_1, *(__m128*)&hi);
        if (IsSegmentClearExceptMover(&lo, &hi, param_2, false)) {
            if (!param_3 || IsSegmentClearOfCreatures(lo.x, lo.y, hi.x, hi.y, param_2, 0, 0, 0, 0))
                return 1;
        }
    }
    return 0;
}
