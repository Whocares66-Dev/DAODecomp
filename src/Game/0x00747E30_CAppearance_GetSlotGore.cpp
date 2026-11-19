// Candidate for 0x00747E30 CAppearance::GetSlotGore.

class CAppearance {
public:
    char pad0[0x180];                      // 0x00..0x17F
    float gore[7];                         // +0x180
    float GetSlotGore(unsigned char slot);
};

// FUNCTION: 0x00747E30
float CAppearance::GetSlotGore(unsigned char slot)
{
    if (slot < 7) {
        return gore[slot];
    }
    return 0.0f;
}
