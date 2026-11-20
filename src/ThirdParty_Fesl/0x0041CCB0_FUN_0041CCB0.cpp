#include <string.h>
extern const char* DAT_00BF1084;
// Copies the configured FESL value into a 0x20-byte buffer.
// FUNCTION: 0x0041CCB0
char* __fastcall FUN_0041CCB0(char* dst)
{
    if (!DAT_00BF1084)
        *dst = 0;
    else
        strncpy(dst, DAT_00BF1084, 32);
    *(int*)(dst + 0x20) = 0;
    *(int*)(dst + 0x24) = 0;
    return dst;
}
