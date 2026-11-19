// Candidate for 0x00747E50 CAppearance::SetSlotGore. Check: python tools/daocheck.py <this file>

class CAppearance {
public:
    char pad0[0x180];                      // 0x00..0x17F
    float gore[7];                         // +0x180
    void SetSlotGore(unsigned char slot, float value);
};

// FUNCTION: 0x00747E50
void CAppearance::SetSlotGore(unsigned char slot, float value)
{
    if (slot < 7) {
        gore[slot] = value;
    }
}
