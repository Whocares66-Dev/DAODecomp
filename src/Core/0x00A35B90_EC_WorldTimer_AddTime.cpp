namespace EC {
class WorldTimer {
public:
    int AddTime(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs);
    char pad0[0x4c];
    int millisecondsPerDay;
};
}

// FUNCTION: 0x00A35B90
int EC::WorldTimer::AddTime(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs)
{
    if (ms1 < millisecondsPerDay) {
        if (ms2 < millisecondsPerDay) {
            int day = day2 + day1;
            unsigned int ms = (unsigned int)(ms1 + ms2);
            if (ms >= (unsigned int)millisecondsPerDay) {
                day = day + 1;
                ms = ms - (unsigned int)millisecondsPerDay;
            }
            *outDay = day;
            *outMs = (int)ms;
            return 0;
        }
    }
    return -2;
}
