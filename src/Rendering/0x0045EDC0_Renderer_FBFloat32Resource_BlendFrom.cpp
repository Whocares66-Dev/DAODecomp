#include <math.h>

namespace Renderer {

struct FloatRamp {
    int pad0[3];
    float current;
    int pad1[3];
    bool active;
    char pad2[3];
    void Begin(float* from, float* to, float duration);
};

class FBFloat32Resource {
public:
    int pad0[11];
    float value;
    int pad30[2];
    FloatRamp ramp;
    float GetValue();
    void BlendFrom(void* other, float duration);
};
}

__declspec(noinline) float Renderer::FBFloat32Resource::GetValue()
{
    if (ramp.active)
        return ramp.current;
    return value;
}

// FUNCTION: 0x0045EDC0
void Renderer::FBFloat32Resource::BlendFrom(void* other, float duration)
{
    if (other != 0 && ((int*)other)[1] == 3) {
        float from = ((FBFloat32Resource*)other)->GetValue();
        float d = value - from;
        if (fabs(d) > 0.000001f)
            ramp.Begin(&from, &value, duration);
    }
}
