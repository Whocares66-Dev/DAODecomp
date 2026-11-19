class Clock {
public:
    static unsigned __int64 Microseconds();
};

namespace EC {
class WorldTimer {
public:
    float SinceUpdate();
    char pad0[0x8];
    unsigned __int64 unk8;
    float unk10;
    char pad1[0x40];
    float timeScale;
    bool frozen;
};
}

// FUNCTION: 0x00A35980
float EC::WorldTimer::SinceUpdate()
{
    if (frozen) {
        return 0.0f;
    }
    unsigned __int64 diff = Clock::Microseconds() - unk8;
    union {
        unsigned __int64 q;
        struct {
            unsigned int lo;
            unsigned int hi;
        } p;
    } u;
    u.p.lo = (unsigned int)diff;
    u.p.hi = (unsigned int)(diff >> 32);
    unsigned int sgnSrc = u.p.hi;
    u.p.hi &= 0x7fffffffu;
    double m = (double)(__int64)u.q;
    u.p.lo = 0;
    u.p.hi = sgnSrc & 0x80000000u;
    double s = (double)(__int64)u.q;
    double v = m + (-s);
    return (float)(v / 1000000.0 * timeScale);
}
