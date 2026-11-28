#pragma optimize("s", on)
extern int DAT_00C3FAD4;
struct LcdFunctions
{
    int pad0[24];
    unsigned long(__stdcall *unk60)(int, int, int);
};
extern LcdFunctions *DAT_00C4DAE4;

// Returns an error when uninitialized, otherwise forwards the request through
// slot 24.
// FUNCTION: 0x00908FF7
unsigned long __stdcall FUN_00908FF7(int a, int b, int c)
{
    if (!DAT_00C3FAD4)
        return 0x426;
    LcdFunctions *table = DAT_00C4DAE4;
    return table->unk60(a, b, c);
}
