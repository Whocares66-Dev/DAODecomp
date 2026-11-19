#include <math.h>

namespace Animation {
class WeightTween {
public:
    void SetLinear(float target, float blend);
    void SetImmediate(float value);
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
};
}

// FUNCTION: 0x00815130
void Animation::WeightTween::SetLinear(float target, float blend) {
    if (target == unk4) {
        SetImmediate(target);
        return;
    }
    unk0 = 1;
    unk14 = 0.0f;
    float old = unk4;
    unk8 = old;
    unkC = target;
    unk10 = blend / fabsf(target - old);
}
