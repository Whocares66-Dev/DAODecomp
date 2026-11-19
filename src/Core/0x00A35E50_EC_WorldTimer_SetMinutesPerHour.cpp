namespace EC {
class WorldTimer {
public:
    void SetMinutesPerHour(unsigned char minutes);
    char pad0[0x48];
    int minutesPerHour;
    int millisecondsPerDay;
    int secondsPerDay;
};
}

// FUNCTION: 0x00A35E50
void EC::WorldTimer::SetMinutesPerHour(unsigned char minutes)
{
    minutesPerHour = minutes;
    if (minutes == 0) {
        minutesPerHour = 1;
    }
    int m = minutesPerHour;
    secondsPerDay = m * 0x5a0;
    millisecondsPerDay = m * 0x15f900;
}
