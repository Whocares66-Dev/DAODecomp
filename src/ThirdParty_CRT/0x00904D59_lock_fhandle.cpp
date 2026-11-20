#include <windows.h>

struct ioinfo {
    intptr_t osfhnd;
    char pad4[4];
    int lockinitflag;
    CRITICAL_SECTION lock;
    char pad24[28];
};
extern ioinfo* __pioinfo[];

void __cdecl _lock(int);
void __cdecl _unlock(int);
int __cdecl __crtInitCritSecAndSpinCount(LPCRITICAL_SECTION, DWORD);

#pragma optimize("s", on)
// Locks the per-file-handle critical section, initializing it on first use.
// FUNCTION: 0x00904D59
int __cdecl __lock_fhandle(int _Filehandle)
{
    ioinfo* pio = __pioinfo[_Filehandle >> 5] + (_Filehandle & 0x1f);
    int retval = 1;

    if (!pio->lockinitflag) {
        _lock(10);
        __try {
            if (!pio->lockinitflag) {
                if (!__crtInitCritSecAndSpinCount(&pio->lock, 4000))
                    retval = 0;
                pio->lockinitflag++;
            }
        }
        __finally {
            _unlock(10);
        }
    }
    if (retval)
        EnterCriticalSection(&__pioinfo[_Filehandle >> 5][_Filehandle & 0x1f].lock);
    return retval;
}
