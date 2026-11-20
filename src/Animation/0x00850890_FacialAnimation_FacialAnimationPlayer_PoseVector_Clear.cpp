#include <vector>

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

class PoseVector : public std::vector<PoseEntry> {
public:
    void Clear(bool release);
};

// FUNCTION: 0x00850890
void PoseVector::Clear(bool release)
{
    if (release) {
        clear();
        std::vector<PoseEntry>().swap(*this);
    } else if (_Myfirst != 0 && size() != 0) {
        resize(0, PoseEntry());
    }
}

}
}
