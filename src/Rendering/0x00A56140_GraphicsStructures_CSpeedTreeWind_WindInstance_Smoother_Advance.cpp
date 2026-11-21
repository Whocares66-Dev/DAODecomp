#include <math.h>
namespace GraphicsStructures {
class CSpeedTreeWind {
public:
    class WindInstance {
    public:
        class Smoother {
        public:
            float unk0;
            float unk4;
            float unk8;
            float unkC;
            void Advance(float a, float b, float c);
        };
    };
};
}

// FUNCTION: 0x00A56140
void GraphicsStructures::CSpeedTreeWind::WindInstance::Smoother::Advance(float a, float b, float c)
{
    if (a > 1.0) a = 1.0;
    float fVar2 = a * b * (unk0 - unk4);
    if (c != 0.0f) {
        if (fabsf(fVar2) > fabsf(unk8)) {
            if (a > 0.0f) {
                if (unkC > 0.0f) {
                    float d = fVar2 / a - unk8 / unkC;
                    if (d < -c) d = -c;
                    if (d > c) d = c;
                    fVar2 = d * a + unk8;
                }
            }
        }
        unk8 = fVar2;
        unkC = a;
    }
    unk4 = fVar2 + unk4;
}

