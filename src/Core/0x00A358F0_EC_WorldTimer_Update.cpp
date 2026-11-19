namespace Clock {
unsigned __int64 Microseconds();
}

namespace EC {
class WorldTimer {
public:
    double Update();
    char pad0[0x8];
    unsigned __int64 unk8;
    float unk10;
    char pad1[0x4];
    double unk18;
    char pad2[0x34];
    float timeScale;
    unsigned char frozen;
};
}

// FUNCTION: 0x00A358F0
double EC::WorldTimer::Update()
{
    if (frozen == 1) {
        return 0.0;
    }
    unsigned __int64 now = Clock::Microseconds();
    if ((__int64)now >= (__int64)unk8) {
        unk10 = (float)((double)(__int64)(now - unk8) / 1000000.0);
    }
    float step;
    if ((double)unk10 < (double)0.1f) {
        step = unk10;
    } else {
        step = 0.1f;
    }
    unk8 = now;
    float dt = timeScale * step;
    unk10 = dt;
    unk18 = unk18 + (double)dt;
    return unk18;
}
