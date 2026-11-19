// Candidate for 0x00747B40 CAppearance::SetOriginalType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CAppearance {
public:
    short pad0[0x2d];                      // 0x00..0x59
    unsigned short originalAppearanceType; // +0x5A
    void SetOriginalType(unsigned short type);
};

// FUNCTION: 0x00747B40
void CAppearance::SetOriginalType(unsigned short type)
{
    originalAppearanceType = type;
}
