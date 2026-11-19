// Candidate for 0x00747EB0 CAppearance::SetHeadPartVariation.

class CAppearance {
public:
    char pad0[0x1a8];                      // 0x00..0x1A7
    unsigned char headPartVariation[6];    // +0x1A8
    void SetHeadPartVariation(unsigned char part, unsigned char value);
};

// FUNCTION: 0x00747EB0
void CAppearance::SetHeadPartVariation(unsigned char part, unsigned char value)
{
    if (part < 6) {
        headPartVariation[part] = value;
    }
}
