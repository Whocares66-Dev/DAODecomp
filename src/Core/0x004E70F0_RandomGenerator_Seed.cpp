// Candidate for 0x004E70F0 RandomGenerator::Seed.

class RandomGenerator {
public:
    unsigned int state[4];
    unsigned int mask[4];
    unsigned int rightShift[4];
    unsigned int degree[4];
    unsigned int leftShiftXor[4];
    unsigned int leftShiftMasked[4];
    unsigned int seeded;

    unsigned int Next();
    void Seed(unsigned int p1, unsigned int p2, unsigned int p3, unsigned int p4);
};

// FUNCTION: 0x004E70F0
void RandomGenerator::Seed(unsigned int p1, unsigned int p2, unsigned int p3, unsigned int p4)
{
    static unsigned int s_allOnesMask = 0xffffffff;
    unsigned int r0 = degree[0] - leftShiftMasked[0];
    unsigned int r1 = degree[1] - leftShiftMasked[1];
    unsigned int r2 = degree[2] - leftShiftMasked[2];
    unsigned int r3 = degree[3] - leftShiftMasked[3];
    rightShift[3] = r3;
    mask[0] = s_allOnesMask << (32 - degree[0]);
    mask[1] = s_allOnesMask << (32 - degree[1]);
    unsigned int m3 = s_allOnesMask << (32 - degree[3]);
    unsigned int m2 = s_allOnesMask << (32 - degree[2]);
    seeded = 1;
    rightShift[0] = r0;
    rightShift[1] = r1;
    rightShift[2] = r2;
    mask[2] = m2;
    mask[3] = m3;
    if (p1 > (1u << r0)) state[0] = p1;
    if (p2 > (1u << r1)) state[1] = p2;
    if (p3 > (1u << r2)) state[2] = p3;
    if (p4 > (1u << r3)) state[3] = p4;
    Next();
}
