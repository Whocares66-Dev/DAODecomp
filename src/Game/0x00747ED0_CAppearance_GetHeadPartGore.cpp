// Candidate for 0x00747ED0 CAppearance::GetHeadPartGore.

class CAppearance {
public:
    char pad0[0x1b0];                      // 0x00..0x1AF
    float headPartGore[6];                 // +0x1B0
    float GetHeadPartGore(unsigned char part);
};

// FUNCTION: 0x00747ED0
float CAppearance::GetHeadPartGore(unsigned char part)
{
    if (part < 6) {
        return headPartGore[part];
    }
    return 0.0f;
}
