// Candidate for 0x0053DF30 RandomSignedUnitFloat.

extern unsigned int g_randomState;   // 0x00C31994

// FUNCTION: 0x0053DF30
float __cdecl RandomSignedUnitFloat(void)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)(int)((g_randomState >> 0x10) & 0x7fff) * 6.103701889514923e-05 - 1.0;
}
