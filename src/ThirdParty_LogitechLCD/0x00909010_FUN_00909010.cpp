#pragma optimize("s", on)
extern int DAT_00C3FAD4;
typedef int (__stdcall *LCDCallback)(int, int, int);
extern LCDCallback* DAT_00C4DAE4;
// Returns an error when uninitialized, otherwise forwards three arguments.
// FUNCTION: 0x00909010
int __stdcall FUN_00909010(int a, int b, int c)
{
    if (!DAT_00C3FAD4)
        return 0x426;
    return DAT_00C4DAE4[8](a, b, c);
}

