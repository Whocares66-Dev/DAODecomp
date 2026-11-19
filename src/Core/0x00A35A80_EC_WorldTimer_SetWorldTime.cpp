namespace EC {
class WorldTimer {
public:
    void Advance();
    unsigned __int64 TotalMicroseconds();
    char pad0[0x38];
    int frozenDay;
    int frozenMilliseconds;
    int dayOffset;
    int millisecondOffset;
    int pad1;
    int millisecondsPerDay;
    int pad2[2];
    bool frozen;

    void SetWorldTime(int day, int ms, bool update);
};
}

// FUNCTION: 0x00A35A80
void EC::WorldTimer::SetWorldTime(int day, int ms, bool update)
{
    if (update == true) {
        Advance();
    }
    __int64 q = (__int64)TotalMicroseconds() / 1000;
    int days = (int)(q / millisecondsPerDay);
    int rem = (int)(q % millisecondsPerDay);
    dayOffset = day - days;
    millisecondOffset = ms - rem;
    if (frozen) {
        frozenDay = day;
        frozenMilliseconds = ms;
    }
}
