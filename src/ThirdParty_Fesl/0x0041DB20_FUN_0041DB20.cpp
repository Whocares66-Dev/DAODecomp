#include <time.h>

class FeslClock {
public:
    int FUN_0041DB20(__time64_t in);
    void FUN_0041D9F0(int mon, unsigned char mday, unsigned short year, unsigned char hour, unsigned char min, unsigned char sec);
};

// FUNCTION: 0x0041DB20
int FeslClock::FUN_0041DB20(__time64_t in)
{
    __time64_t t = in;
    tm* p = _gmtime64(&t);
    if (p == 0) {
        return -1;
    }
    FUN_0041D9F0(p->tm_mon + 1, (unsigned char)p->tm_mday, (unsigned short)(p->tm_year + 0x76c),
                 (unsigned char)p->tm_hour, (unsigned char)p->tm_min, (unsigned char)p->tm_sec);
    return 0;
}
