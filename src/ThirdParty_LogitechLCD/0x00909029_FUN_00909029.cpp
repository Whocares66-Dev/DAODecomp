#pragma optimize("s", on)
extern int DAT_00C3FAD4;
struct LcdFunctions
{
    int pad[10];
    unsigned long(__stdcall *call)(int);
};
extern LcdFunctions *DAT_00C4DAE4;

// Returns an error when uninitialized, otherwise forwards to the function
// table.
// FUNCTION: 0x00909029
unsigned long __stdcall FUN_00909029(int arg)
{
    if (!DAT_00C3FAD4)
        return 0x426;
    LcdFunctions *p = DAT_00C4DAE4;
    return p->call(arg);
}
