namespace FacialAnimation {
namespace FacialAnimationPlayer {
class PoseEntry {
public:
    int unk00;
    float unk04[20];
    int unk54;
    PoseEntry& operator=(const PoseEntry& o);
};
}
}

using namespace FacialAnimation::FacialAnimationPlayer;

// FUNCTION: 0x0084E9A0
PoseEntry& PoseEntry::operator=(const PoseEntry& o) {
    unk00 = o.unk00;
    unk04[0] = o.unk04[0];
    unk04[1] = o.unk04[1];
    unk04[2] = o.unk04[2];
    unk04[3] = o.unk04[3];
    unk04[4] = o.unk04[4];
    unk04[5] = o.unk04[5];
    unk04[6] = o.unk04[6];
    unk04[7] = o.unk04[7];
    unk04[8] = o.unk04[8];
    unk04[9] = o.unk04[9];
    unk04[10] = o.unk04[10];
    unk04[11] = o.unk04[11];
    unk04[12] = o.unk04[12];
    unk04[13] = o.unk04[13];
    unk04[14] = o.unk04[14];
    unk04[15] = o.unk04[15];
    unk04[16] = o.unk04[16];
    unk04[17] = o.unk04[17];
    unk04[18] = o.unk04[18];
    unk04[19] = o.unk04[19];
    unk54 = o.unk54;
    return *this;
}
