typedef __int64 i64;

namespace EC {
class WorldTimer {
public:
    unsigned __int64 TotalMicroseconds();
    char pad0[0x38];
    int frozenDay;
    int frozenMilliseconds;
    int dayOffset;
    int millisecondOffset;
    int pad1;
    int millisecondsPerDay;
    char pad2[0x8];
    unsigned char frozen;

    void WorldTime(int* day, unsigned int* ms);
};
}

// FUNCTION: 0x00A35AF0
void EC::WorldTimer::WorldTime(int* day, unsigned int* ms)
{
    unsigned __int64 now = TotalMicroseconds();
    if (frozen == 1) {
        *day = frozenDay;
        *ms = frozenMilliseconds;
        return;
    }
    i64 total = (i64)now / 1000;
    int days = (int)(total / millisecondsPerDay);
    int rem = (int)(total % millisecondsPerDay);
    int d = dayOffset + days;
    unsigned int m = (unsigned int)(millisecondOffset + rem);
    unsigned int upd = (unsigned int)millisecondsPerDay;
    while (m > 0xffffffffu - upd) {
        d = d - 1;
        m = m + upd;
    }
    while (m >= upd) {
        d = d + 1;
        m = m - upd;
    }
    *day = d;
    *ms = m;
}
