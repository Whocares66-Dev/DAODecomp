// Candidate for 0x00747E90 CAppearance::GetHeadPartVariation.

class CAppearance {
public:
    char pad0[0x1a8];                      // 0x00..0x1A7
    unsigned char headPartVariation[6];    // +0x1A8
    unsigned char GetHeadPartVariation(unsigned char part);
};

// FUNCTION: 0x00747E90
unsigned char CAppearance::GetHeadPartVariation(unsigned char part)
{
    if (part < 6) {
        return headPartVariation[part];
    }
    return 0xff;
}
