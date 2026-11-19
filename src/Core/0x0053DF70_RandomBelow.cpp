// Candidate for 0x0053DF70 RandomBelow.

extern unsigned int g_randomState;

// FUNCTION: 0x0053DF70
unsigned int RandomBelow(unsigned int param_1)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return ((g_randomState >> 0x10) & 0x7fff) % param_1;
}
