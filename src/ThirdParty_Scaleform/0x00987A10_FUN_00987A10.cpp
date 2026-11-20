// Candidate for 0x00987A10 FUN_00987A10. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.
void FUN_009879C0();

// FUNCTION: 0x00987A10
void __stdcall FUN_00987A10(unsigned count)
{
    for (; count > 0; --count)
        FUN_009879C0();
}
