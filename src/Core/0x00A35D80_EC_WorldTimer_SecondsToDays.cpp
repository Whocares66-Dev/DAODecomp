namespace EC {
class WorldTimer {
public:
    int SecondsToDays(float seconds);
    char pad0[0x50];
    int secondsPerDay;
};
}

// FUNCTION: 0x00A35D80
int EC::WorldTimer::SecondsToDays(float seconds)
{
    float spd = (float)secondsPerDay;
    if (seconds < spd) {
        return 0;
    }
    float remaining = seconds; int count = 0; while (remaining >= spd) { remaining -= spd; ++count; } return count;
}
