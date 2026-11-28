// Candidate for 0x008B5AB0 FUN_008B5AB0. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

namespace ECMemory
{
void __cdecl Free(void *p);
}

// FUNCTION: 0x008B5AB0
void __fastcall FUN_008B5AB0(int *param_1)
{
    if (param_1[1] != 0)
        ECMemory::Free((void *)param_1[1]);
    if (param_1[3] != 0)
        ECMemory::Free((void *)param_1[3]);
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
}
