// Candidate for 0x008150F0 Animation::WeightTween::WeightTween. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Animation {
class WeightTween {
public:
    WeightTween();
    int unk0;
    float unk4;
};
}

// FUNCTION: 0x008150F0
Animation::WeightTween::WeightTween() {
    unk4 = 0.0f;
    unk0 = 0;
}
