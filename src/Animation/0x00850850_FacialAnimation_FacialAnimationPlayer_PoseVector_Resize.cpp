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
    PoseEntry() {
        unk4 = 0.0f;
        unk8 = 0.0f;
        unkC = 0.0f;
        unk10 = 1.0f;
        unk38 = 1.0f;
        unk2C = 0.0f;
        unk30 = 0.0f;
        unk34 = 0.0f;
    }
    PoseEntry(const PoseEntry& o) {}
    ~PoseEntry() {}
};

}
}

namespace std {
template <class T>
struct vector {
    void resize(unsigned int n, T v);
};
}

namespace FacialAnimation {
namespace FacialAnimationPlayer {

class PoseVector : public std::vector<PoseEntry> {
public:
    void Resize(unsigned int count);
};

// FUNCTION: 0x00850850
void PoseVector::Resize(unsigned int count) {
    resize(count, PoseEntry());
}

}
}
