// Candidate for 0x007480C0 CAppearance::IsChestMassiveNoBoots. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CAppearance {
public:
    short pad0[0x95];                    // 0x00..0x129
    unsigned short slotBaseItem[7];      // +0x12A
    bool IsChestMassiveNoBoots() const;
};

// FUNCTION: 0x007480C0
bool CAppearance::IsChestMassiveNoBoots() const
{
    return slotBaseItem[0] == 0x16;
}
