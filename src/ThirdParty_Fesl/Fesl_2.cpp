#include <time.h>

namespace Fesl {
class FeslDateTime {
public:
    unsigned char unk0[4];
    signed char f4;
    signed char f5;
    short f6;
    signed char f8;
    signed char f9;
    signed char fa;
    __time64_t ToTime64();
};
}

extern "C" __time64_t __cdecl _mkgmtime64(struct tm*);

namespace Fesl {
struct Allocator { static int GetInstance(); };
}
extern int DAT_00c1d9e0;
int FID_conflict__wprintf(const char* fmt, ...);

// From src/ThirdParty_Fesl/0x0041DB90_Fesl_FeslDateTime_ToTime64.cpp
// FUNCTION: 0x0041DB90
namespace Fesl {
__time64_t FeslDateTime::ToTime64() {
    struct tm value;
    value.tm_year = this->f6 - 1900;
    value.tm_mon = this->f4 - 1;
    value.tm_mday = this->f5;
    value.tm_hour = this->f8;
    value.tm_min = this->f9;
    value.tm_sec = this->fa;
    value.tm_isdst = 0;
    return _mkgmtime64(&value);
}
}

// From src/ThirdParty_Fesl/0x00422470_Fesl_Allocator_GetInstance.cpp
// FUNCTION: 0x00422470
int Fesl::Allocator::GetInstance()
{
    if (DAT_00c1d9e0 == 0) {
        FID_conflict__wprintf("no FESL allocator defined\n");
    }
    return DAT_00c1d9e0;
}
