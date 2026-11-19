// Candidate for 0x0073D540 RandomSymmetric. Check: python tools/daocheck.py <this file>

extern unsigned int g_randomSymmetricSeed;

// FUNCTION: 0x0073D540
int RandomSymmetric(int n)
{
    g_randomSymmetricSeed = g_randomSymmetricSeed * 0x343fd + 0x269ec3;
    int r = (int)((g_randomSymmetricSeed >> 0x10) & 0x7fff);
    return r % (n * 2) - n;
}
