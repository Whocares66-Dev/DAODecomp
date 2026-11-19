// Candidate for 0x0053DEF0 RandomUnitFloat. Check: python tools/daocheck.py <this file>

extern unsigned int g_randomState;

// FUNCTION: 0x0053DEF0
float RandomUnitFloat(void)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)(int)((g_randomState >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
}
