#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
extern "C" void __cdecl _lock(int);
extern "C" void __cdecl _unlock(int);
extern FILE** DAT_00c4ca80;
extern int DAT_00c4daa0;
#pragma optimize("s", on)
// FUNCTION: 0x00904FB5
int __cdecl fcloseall_candidate() {
    int count = 0;
    _lock(1);
    __try {
        for (int i = 3; i < DAT_00c4daa0; ++i) {
            if (DAT_00c4ca80[i]) {
                if ((DAT_00c4ca80[i]->_flag & 0x83) && fclose(DAT_00c4ca80[i]) != -1)
                    ++count;
                if (i >= 20) {
                    DeleteCriticalSection((LPCRITICAL_SECTION)(DAT_00c4ca80[i] + 1));
                    free(DAT_00c4ca80[i]);
                    DAT_00c4ca80[i] = 0;
                }
            }
        }
    } __finally { _unlock(1); }
    return count;
}

