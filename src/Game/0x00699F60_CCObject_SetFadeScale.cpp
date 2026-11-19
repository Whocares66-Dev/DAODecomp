// Candidate for 0x00699F60 CCObject::SetFadeScale. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    int pad0[0x4A];
    float fadeScale;
    void SetFadeScale(float value);
};

// FUNCTION: 0x00699F60
void CCObject::SetFadeScale(float value)
{
    fadeScale = value;
}
