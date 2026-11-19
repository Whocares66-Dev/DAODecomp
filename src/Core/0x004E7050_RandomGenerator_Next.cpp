// Candidate for 0x004E7050 RandomGenerator::Next.

class RandomGenerator {
public:
    unsigned int state[4];
    unsigned int mask[4];
    unsigned int rightShift[4];
    unsigned int unk30[4];
    unsigned int leftShiftXor[4];
    unsigned int leftShiftMasked[4];

    unsigned int Next();
};

// FUNCTION: 0x004E7050
unsigned int RandomGenerator::Next()
{
    unsigned int s0 = state[0];
    unsigned int n0 = (((s0 << leftShiftXor[0]) ^ s0) >> rightShift[0]) ^ ((mask[0] & s0) << leftShiftMasked[0]);
    state[0] = n0;
    unsigned int s1 = state[1];
    unsigned int n1 = (((s1 << leftShiftXor[1]) ^ s1) >> rightShift[1]) ^ ((mask[1] & s1) << leftShiftMasked[1]);
    state[1] = n1;
    unsigned int s2 = state[2];
    unsigned int n2 = (((s2 << leftShiftXor[2]) ^ s2) >> rightShift[2]) ^ ((mask[2] & s2) << leftShiftMasked[2]);
    state[2] = n2;
    unsigned int s3 = state[3];
    unsigned int n3 = (((s3 << leftShiftXor[3]) ^ s3) >> rightShift[3]) ^ ((mask[3] & s3) << leftShiftMasked[3]);
    state[3] = n3;
    return n3 ^ n2 ^ n1 ^ n0;
}
