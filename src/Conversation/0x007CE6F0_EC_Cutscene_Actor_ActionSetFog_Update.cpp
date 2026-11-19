#include <xmmintrin.h>

namespace Graphics {
void SetFogOverride(const void* fog_or_null);
}

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionSetFog {
public:
    int pad0[10];
    unsigned char field_0x28;
    unsigned char pad29[7];
    __m128 field_0x30;
    float field_0x40;
    float field_0x44;
    float field_0x48;
    void Update(float dt, float tLocal);
};
}
}
}

// FUNCTION: 0x007CE6F0
void EC::Cutscene::Actor::ActionSetFog::Update(float dt, float tLocal)
{
    struct __declspec(align(16)) FogBlock {
        float a, b, c, d;
        float f40;
        float f44;
        float f48;
    } local;
    local.f44 = this->field_0x44;
    *(__m128*)&local = this->field_0x30;
    local.f40 = this->field_0x40;
    local.f48 = this->field_0x48;
    Graphics::SetFogOverride(this->field_0x28 ? &local : 0);
}
