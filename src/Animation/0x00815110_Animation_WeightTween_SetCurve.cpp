// Candidate for 0x00815110 Animation::WeightTween::SetCurve.

namespace Animation {
class WeightTween {
public:
    void SetCurve(void* c, unsigned char fade);
    int unk0;
    int unk4;
    void* curve;
    float unkC;
    unsigned char fadeIn;
    unsigned char pad11[3];
    float unk14;
};
}

// FUNCTION: 0x00815110
void Animation::WeightTween::SetCurve(void* c, unsigned char fade) {
    unk14 = 0.0f;
    unkC = 0.0f;
    unk0 = 3;
    curve = c;
    fadeIn = fade;
}
