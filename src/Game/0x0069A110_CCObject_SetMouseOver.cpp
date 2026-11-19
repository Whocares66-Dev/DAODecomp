// Candidate for 0x0069A110 CCObject::SetMouseOver. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    int pad0[0x10B];
    unsigned char unk42C;
    unsigned char unk42D;
    unsigned char unk42E;
    unsigned char unk42F;
    void UpdateGlow();
    void SetMouseOver(bool value);
};

// FUNCTION: 0x0069A110
void CCObject::SetMouseOver(bool value)
{
    unk42F = value;
    UpdateGlow();
}
