#include <windows.h>
#include "DirtySDK/Crypt.h"

namespace DirtySDK {
extern int g_netIdleThreadRun;
extern volatile int g_netIdleThreadBusy;
extern int DAT_00c1da58;
extern CRITICAL_SECTION DAT_00c1da5c;
extern int DAT_00c1da7c;
extern CRITICAL_SECTION DAT_00c1da80;

namespace DirtySDK {

// From src/ThirdParty_DirtySDK/0x00444C60_DirtySDK_NetLibDestroy.cpp
// FUNCTION: 0x00444C60
void NetLibDestroy() {
    g_netIdleThreadRun = 0;
    while (g_netIdleThreadBusy > 0) Sleep(1);
    DAT_00c1da58 = 0;
    DeleteCriticalSection(&DAT_00c1da5c);
    DAT_00c1da7c = 0;
    DeleteCriticalSection(&DAT_00c1da80);
}
}

// From src/ThirdParty_DirtySDK/0x00451080_DirtySDK_CryptBigSub.cpp
// FUNCTION: 0x00451080
static unsigned int CryptBigSub(unsigned short* dst, const unsigned short* src1, const unsigned short* src2, int width) {
    src1 += width;
    src2 += width;
    dst += width;
    unsigned int borrow = 0;
    for (; width > 0; --width) {
        unsigned int diff = (unsigned int)*--src1 - (unsigned int)*--src2 - borrow;
        *--dst = (unsigned short)diff;
        borrow = (diff >> 16) & 1;
    }
    return borrow;
}

void CryptBigModExp(void* result, void* base, int exponentSize, int modulusSize) {
    CryptBigSub((unsigned short*)result, (const unsigned short*)base, (const unsigned short*)result, modulusSize);
}

}
