// Candidate for 0x007CD360 EC::Cutscene::Actor::ActionPlayAnimation::ResetAppliedGad.
#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
    static Vector4f* UnitW();
};
}

namespace EC { namespace Cutscene { namespace Actor {
class ActionPlayAnimation {
public:
    char pad0[0x90];
    __m128 gad;   // 0x90
    float unkA0;
    float unkA4;
    float unkA8;
    float unkAC;
    void ResetAppliedGad();
};
}}}

// FUNCTION: 0x007CD360
void EC::Cutscene::Actor::ActionPlayAnimation::ResetAppliedGad()
{
    struct __declspec(align(16)) Quad { float x, y, z, w; };
    Quad zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    gad = *(__m128*)&zero;
    Math::Vector4f* u = Math::Vector4f::UnitW();
    unkA0 = u->x;
    unkA4 = u->y;
    unkA8 = u->z;
    unkAC = u->w;
}
