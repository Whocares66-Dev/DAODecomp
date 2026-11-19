namespace EC {
class WorldTimer {
public:
    void SetDateTime(int year, int month, int day, int hour, int minute, int second, int ms, int flag);
    void SetWorldTime(int day, int ms, int update);
    int DayNumber(unsigned int year, unsigned int month, unsigned int day);
    int MillisecondsOfDay(unsigned int hour, unsigned int minute, unsigned int second, int ms);
    char pad0[0x20];
    unsigned char fixedStep;
    int fixedStepRate;
};
}

// FUNCTION: 0x00A35E80
void EC::WorldTimer::SetDateTime(int year, int month, int day, int hour, int minute, int second, int ms, int flag)
{
    SetWorldTime(DayNumber(year, month, day), MillisecondsOfDay(hour, minute, second, ms), flag);
}
