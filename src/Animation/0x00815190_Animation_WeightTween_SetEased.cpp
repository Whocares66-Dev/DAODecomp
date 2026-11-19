#include <math.h>

namespace Animation {
class WeightTween {
public:
    void SetEased(float target, float blend);
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
};
}

// FUNCTION: 0x00815190
void Animation::WeightTween::SetEased(float target, float blend) {
    if (target != unk4) {
        unk0 = 2;
        unk14 = 0.0f;
        float old = unk4;
        unk8 = old;
        unkC = target;
        unk10 = blend / fabsf(target - old);
    }
}
