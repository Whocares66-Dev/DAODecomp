// Candidate for 0x007A23F0 AnimationPlacement::AnimationPlacement.

struct Vec3f {
    float x;
    float y;
    float z;
    Vec3f() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct AnimationPlacementBase {
    bool unk0;
    bool unk1;
    AnimationPlacementBase() : unk0(false), unk1(false) {}
};

class AnimationPlacement : public AnimationPlacementBase {
public:
    AnimationPlacement();
    char pad2[0xE];
    Vec3f pos;
    float unk1C;
    float unk20;
    float unk24;
    bool unk28;
};

// FUNCTION: 0x007A23F0
AnimationPlacement::AnimationPlacement()
{
    unk28 = false;
    unk20 = 0.0f;
    unk24 = 1.0f;
}
