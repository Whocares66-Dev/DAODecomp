// Candidate for 0x00694E10 CCObject::SetHighlighted. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    int pad0[0x10B];
    unsigned char unk42C;
    unsigned char highlighted;
    void SetHighlighted(bool value);
};

// FUNCTION: 0x00694E10
void CCObject::SetHighlighted(bool value)
{
    highlighted = value;
}
