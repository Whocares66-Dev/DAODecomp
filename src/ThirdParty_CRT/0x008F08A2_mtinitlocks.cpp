// Initialises the CRT's 36 preallocated locks (_mtinitlocks).
struct CritSect { int a[6]; };
struct LockEntry { CritSect* lock; int kind; };

extern CritSect DAT_00C3F5D8[];
extern LockEntry DAT_00C15C60[];

int __cdecl __crtInitCritSecAndSpinCount(CritSect* cs, unsigned long spinCount);

#pragma optimize("s", on)
// FUNCTION: 0x008F08A2
int __cdecl _mtinitlocks(void)
{
    int locknum;
    CritSect* pcs;
    locknum = 0;
    pcs = DAT_00C3F5D8;
    for (; locknum < 0x24; locknum++) {
        if (DAT_00C15C60[locknum].kind == 1) {
            DAT_00C15C60[locknum].lock = pcs++;
            if (!__crtInitCritSecAndSpinCount(DAT_00C15C60[locknum].lock, 4000)) {
                DAT_00C15C60[locknum].lock = 0;
                return 0;
            }
        }
    }
    return 1;
}
