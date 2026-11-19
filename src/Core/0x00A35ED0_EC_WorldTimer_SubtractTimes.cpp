namespace EC {
class WorldTimer {
public:
    int SubtractTimes(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs);
    int CompareTimes(int day1, int ms1, int day2, int ms2);
    char pad0[0x24];
    int fixedStepRate;
    char pad1[0x24];
    int millisecondsPerDay;
};
}

// FUNCTION: 0x00A35ED0
int EC::WorldTimer::SubtractTimes(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs)
{
    unsigned int mpd;
    int d;
    unsigned int m;
    if (CompareTimes(day1, ms1, day2, ms2) == -1) {
        return -2;
    }
    mpd = millisecondsPerDay;
    d = day1 - day2;
    m = ms1 - ms2;
    if (m >= mpd) {
        d = d - 1;
        m = m + mpd;
    }
    *outDay = d;
    *outMs = m;
    return 0;
}
