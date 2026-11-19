#include <windows.h>

class Offer {
public:
    char pad0[0x173];
    unsigned char stale173;
    bool ParseDate(SYSTEMTIME* systemTime);
    void MarkStaleIfOlderThanADay();
};

// FUNCTION: 0x00498830
void Offer::MarkStaleIfOlderThanADay()
{
    SYSTEMTIME now;
    SYSTEMTIME date;
    double nowVariant;
    double dateVariant;
    int r;

    stale173 = 0;
    GetSystemTime(&now);
    if (ParseDate(&date)) {
        SystemTimeToVariantTime(&now, &nowVariant);
        SystemTimeToVariantTime(&date, &dateVariant);
        if (nowVariant - dateVariant > 1.0) {
            r = 1;
        } else {
            r = 0;
        }
        stale173 = r;
    }
}
