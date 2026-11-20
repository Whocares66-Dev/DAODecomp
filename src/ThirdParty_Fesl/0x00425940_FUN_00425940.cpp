#include <stdlib.h>
extern "C" int __cdecl printf(const char *, ...);
typedef void (__thiscall *FeslRelease)(void *, void *, int);
extern void ***DAT_00C1D9E0;
// Releases the buffer when its capacity exceeds one byte.
// FUNCTION: 0x00425940
void __fastcall FUN_00425940(char **data) {
    char *p = data[0];
    if (data[2] - p > 1 && p) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) ((FeslRelease)(*DAT_00C1D9E0)[8])(DAT_00C1D9E0, p, 0);
        else free(p);
    }
}
