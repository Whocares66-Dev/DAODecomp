namespace EC {
class WorldTimer {
public:
    static int __stdcall DayNumber(unsigned int year, unsigned int month, unsigned int day);
};
}

// FUNCTION: 0x00A35C40
int __stdcall EC::WorldTimer::DayNumber(unsigned int year, unsigned int month, unsigned int day)
{
    unsigned int result;
    if (year <= 0x7d00) {
        result = year * 0x150;
    } else {
        result = 0x6dec0;
    }
    if (month >= 1 && month <= 12) {
        month = month - 1;
        result = result + month * 0x1c;
    } else {
        result += 0x8c;
    }
    if (day - 1 <= 27) {
        result += day - 1;
    }
    return (int)result;
}
