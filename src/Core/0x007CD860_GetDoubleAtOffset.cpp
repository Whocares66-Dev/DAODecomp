// Candidate for 0x007CD860 GetDoubleAtOffset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// FUNCTION: 0x007CD860
double __cdecl GetDoubleAtOffset(char *base, int offset)
{
    return *(double *)(base + offset);
}
