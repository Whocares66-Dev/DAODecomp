// Candidate for 0x00425C00 FUN_00425C00. Check: python tools/daocheck.py <this file>
// Runs once: registers an atexit handler and sets a done flag, then returns a global.

extern "C" void* DAT_00ae16d4[];
extern unsigned int DAT_00c1da1c;
extern void* DAT_00c1da18;
extern void* DAT_00bf1dec;

int __cdecl atexit(void (__cdecl *func)(void));
void __cdecl FUN_00ad5350(void);

// FUNCTION: 0x00425C00
void* FUN_00425C00(void)
{
    if ((DAT_00c1da1c & 1) == 0) {
        DAT_00c1da1c = DAT_00c1da1c | 1;
        DAT_00c1da18 = DAT_00ae16d4;
        atexit(FUN_00ad5350);
    }
    return DAT_00bf1dec;
}
