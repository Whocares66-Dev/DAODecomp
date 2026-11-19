#include <math.h>

namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
};
}

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance {
    public:
        class Oscillation {
        public:
            void Fill(void* params, float dt, float t);
        private:
            float unk0;
            float* unk4;
            unsigned unk8;
        };
    };
};

}

// FUNCTION: 0x00A562B0
void GraphicsStructures::CSpeedTreeWind::WindInstance::Oscillation::Fill(void* params, float dt, float t)
{
    float* p = (float*)params;
    float amp = p[0] + t * (p[1] - p[0]);
    float x = p[2] + t * (p[3] - p[2]);
    unk0 = x * dt + unk0;
    unsigned n = unk8;
    float fn = (float)n;
    float freq = (float)(6.283180236816406 / fn);
    for (unsigned i = 0; i < n; ++i) {
        float arg = (float)i * freq + unk0;
        float s = sin(arg);
        float* out = (i >= unk8) ? &ECBase::ECStaticArray<float>::s_default : unk4 + i;
        *out = s * amp;
    }
}
