// Candidate for 0x00747E70 CAppearance::GetHeadPartId.

class CAppearance {
public:
    char pad0[0x19c];                      // 0x00..0x19B
    unsigned short headPartId[6];          // +0x19C
    unsigned short GetHeadPartId(unsigned char part);
};

// FUNCTION: 0x00747E70
unsigned short CAppearance::GetHeadPartId(unsigned char part)
{
    if (part < 6) {
        return headPartId[part];
    }
    return 0xffff;
}
