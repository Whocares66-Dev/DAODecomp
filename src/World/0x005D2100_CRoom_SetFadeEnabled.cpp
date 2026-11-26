// Candidate for 0x005D2100 CRoom::SetFadeEnabled. Check: python tools/daocheck.py <this file>

extern float DAT_00AE2E00;   // -1.0f

class CRoom {
public:
    virtual ~CRoom() {}
    void SetFadeEnabled(bool lit);
    int pad0[0x2F0 / 4];      // +0x04 .. +0x2F3 (vftable pointer at +0 is implicit)
    bool fadeEnabled;         // +0x2F4
    int pad1[0x74 / 4];       // +0x2F8 .. +0x36B
    float appliedDarkness;    // +0x36C
};

// FUNCTION: 0x005D2100
void CRoom::SetFadeEnabled(bool lit)
{
    fadeEnabled = lit;
    appliedDarkness = -1.0f;
}
