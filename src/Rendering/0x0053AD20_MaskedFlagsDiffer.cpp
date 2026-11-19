// Candidate for 0x0053AD20 MaskedFlagsDiffer. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// FUNCTION: 0x0053AD20
bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b)
{
    return (mask & a) != (mask & b);
}
