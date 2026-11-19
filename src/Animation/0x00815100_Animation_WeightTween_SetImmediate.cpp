// Candidate for 0x00815100 Animation::WeightTween::SetImmediate. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Animation {
class WeightTween {
public:
    void SetImmediate(float value);
    int unk0;
    float unk4;
};
}

// FUNCTION: 0x00815100
void Animation::WeightTween::SetImmediate(float value) {
    unk0 = 0;
    unk4 = value;
}
