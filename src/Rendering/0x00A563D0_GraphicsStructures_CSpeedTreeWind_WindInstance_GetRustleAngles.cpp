#include <string.h>

namespace ECBase {
template<class T> struct ECStaticArray {
    T* data;
    unsigned int count;
    static T s_default;
    __forceinline T* At(unsigned int index) const {
        return index >= count ? &s_default : data + index;
    }
};
}

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance;
};

class CSpeedTreeWind::WindInstance {
public:
    char pad0[0x3c];
    ECBase::ECStaticArray<float> rustleAngles;
    bool GetRustleAngles(void* out);
};
}

// FUNCTION: 0x00A563D0
bool GraphicsStructures::CSpeedTreeWind::WindInstance::GetRustleAngles(void* out)
{
    ECBase::ECStaticArray<float>* o = (ECBase::ECStaticArray<float>*)out;
    unsigned int count = o->count;
    bool result = false;
    if (count == rustleAngles.count) {
        float* src = rustleAngles.At(0);
        float* dst = &ECBase::ECStaticArray<float>::s_default;
        if (count > 0) {
            dst = o->data;
        }
        memcpy(dst, src, count * 4);
        result = true;
    }
    return result;
}
