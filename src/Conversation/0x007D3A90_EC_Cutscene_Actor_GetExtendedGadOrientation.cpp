#include <vector>

namespace Math {
class Vector4f {
public:
    static void* UnitW();
};
}

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    Quaternion& operator=(const Quaternion& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
};

template<class T> __forceinline T* VecBegin(std::vector<T>& v)
{
    return !v.empty() ? &v.front() : 0;
}

template<class T> __forceinline T* VecEnd(std::vector<T>& v)
{
    return !v.empty() ? &v.back() + 1 : 0;
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetExtendedGadOrientation(void* outQuat);

    struct BlendGadRecord {
        float time;
        float position[3];
        Quaternion orientation;
        bool flag;
    };

    int pad0[0x548 / 4];
    std::vector<BlendGadRecord> extendedList;
};
}
}

// FUNCTION: 0x007D3A90
void* EC::Cutscene::Actor::GetExtendedGadOrientation(void* outQuat)
{
    Quaternion* out = (Quaternion*)outQuat;
    *out = *(Quaternion*)Math::Vector4f::UnitW();
    for (BlendGadRecord* it = VecBegin(extendedList); it != VecEnd(extendedList); ++it) {
        if (it->flag && it->time < 0.0f) {
            *out = Quaternion::Multiply(it->orientation, *out);
        }
    }
    return out;
}
