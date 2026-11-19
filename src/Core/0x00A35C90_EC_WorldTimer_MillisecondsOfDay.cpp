namespace EC {
class WorldTimer {
public:
    int MillisecondsOfDay(unsigned int hour, unsigned int minute, unsigned int second, int ms);
    char pad0[0x48];
    int minutesPerHour;
};
}

// FUNCTION: 0x00A35C90
int EC::WorldTimer::MillisecondsOfDay(unsigned int hour, unsigned int minute, unsigned int second, int ms)
{
    int r;
    if (hour <= 0x17) {
        r = minutesPerHour * hour * 60000;
    } else {
        r = minutesPerHour * 23 * 60000;
    }
    if (minute <= 0x3b) {
        r += minute * 60000;
    } else {
        r += 59 * 60000;
    }
    if (second <= 0x3b) {
        r += second * 1000;
    } else {
        r += 56000;
    }
    return r + ms;
}
