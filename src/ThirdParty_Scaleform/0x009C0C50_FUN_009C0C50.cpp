// Candidate for 0x009C0C50 FUN_009C0C50. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// FUNCTION: 0x009C0C50
int __fastcall FUN_009C0C50(int t)
{
    t -= 1970;
    return (t + 369) / 400 - (t + 69) / 100 + (t + 1) / 4 + t * 365;
}
