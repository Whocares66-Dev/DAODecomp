#include <string.h>
#include <intrin.h>

namespace ECBase {
template<class T> struct ECStaticArray;
template<> struct ECStaticArray<float> {
    static float s_default;
};
}

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance;
};

class CSpeedTreeWind::WindInstance {
public:
    char pad0[0x30];
    float* rockAngles;
    unsigned int rockAngleCount;
    bool GetRockAngles(void* out);
};
}

// FUNCTION: 0x00A56410
bool GraphicsStructures::CSpeedTreeWind::WindInstance::GetRockAngles(void* out)
{
    struct OutArray { float* data; unsigned int count; };
    OutArray* o = (OutArray*)out;
    unsigned int n = o->count;
    bool result = false;
    if (n == rockAngleCount) {
        _ReadWriteBarrier();
        float* src = (rockAngleCount <= 0) ? &ECBase::ECStaticArray<float>::s_default : rockAngles;
        float* dst = &ECBase::ECStaticArray<float>::s_default;
        if (n > 0) {
            dst = o->data;
        }
        memcpy(dst, src, n * 4);
        result = true;
    }
    return result;
}
