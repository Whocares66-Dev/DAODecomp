namespace FacialAnimation {
namespace FacialAnimationPlayer {
struct PoseEntry {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    int pad14[6];
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    int pad3C[7];
    PoseEntry() : unk4(0.0f), unk8(0.0f), unkC(0.0f), unk10(1.0f), unk2C(0.0f), unk30(0.0f), unk34(0.0f), unk38(1.0f) {}
    PoseEntry(const PoseEntry& o) {}
    ~PoseEntry() {}
};
}
}

namespace std {
template<class T> struct vector {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    vector() { unk4 = 0; unk8 = 0; unkC = 0; }
    void resize(unsigned int newSize, T value);
    ~vector();
};
}

namespace FacialAnimation {
namespace FacialAnimationPlayer {
class PoseVector : public std::vector<PoseEntry> {
public:
    PoseVector(unsigned int count);
};
}
}

// FUNCTION: 0x008507C0
FacialAnimation::FacialAnimationPlayer::PoseVector::PoseVector(unsigned int count)
{
    if (count > 0) {
        resize(count, FacialAnimation::FacialAnimationPlayer::PoseEntry());
    }
}
