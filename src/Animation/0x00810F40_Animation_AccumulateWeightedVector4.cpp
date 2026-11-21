#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {
struct V4f { float x, y, z, w; };
class Vector4f {
public:
    void* Scaled(void* out, float s);
    void* DividedByScalar(void* out, float divisor);
    static void* __cdecl Scaled_cdecl(void* out, float scalar, void* vec);
};

}

namespace Animation {
void __stdcall AccumulateWeightedVector4(void* accum, void* sample, float* totalWeight, float weight);
}

// FUNCTION: 0x00810F40
void __stdcall Animation::AccumulateWeightedVector4(void* accum, void* sample, float* totalWeight, float weight)
{
    Math::V4f a;
    Math::V4f b;
    Math::V4f c;
    float* tw = totalWeight;
    void* r = ((Math::Vector4f*)accum)->Scaled(&a, *tw);
    *(Math::V4f*)accum = *(Math::V4f*)r;
    float divisor = weight + *tw;
    *tw = divisor;
    void* d = ((Math::Vector4f*)Math::Vector4f::Scaled_cdecl(&b, weight, sample))->DividedByScalar(&a, divisor);
    void* t = ((Math::VectorUA4f*)accum)->Add(&c, d);
    *(Math::V4f*)accum = *(Math::V4f*)t;
}
