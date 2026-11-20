// Candidate for 0x00915B10 FUN_00915B10. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// FUNCTION: 0x00915B10
unsigned int __fastcall FUN_00915B10(const unsigned int* value)
{
    return (value[3] >> 1) & 1;
}
