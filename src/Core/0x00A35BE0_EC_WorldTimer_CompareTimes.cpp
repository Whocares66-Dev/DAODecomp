namespace EC {
class WorldTimer {
public:
    int CompareTimes(int day1, int ms1, int day2, int ms2);
    char pad0[0x4c];
    int millisecondsPerDay;
};
}

// FUNCTION: 0x00A35BE0
int EC::WorldTimer::CompareTimes(int day1, int ms1, int day2, int ms2)
{
    if (ms1 < 0 || ms1 >= millisecondsPerDay || ms2 < 0 || ms2 >= millisecondsPerDay) {
        return -2;
    }
    if (day1 == day2) {
        if (ms1 > ms2) {
            return 1;
        }
        return (ms1 >= ms2) - 1;
    }
    return day1 > day2 ? 1 : -1;
}
