// Candidate for 0x00695060 CCObject::SetFade. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    int pad0[0x64];
    float fadeValue;
    int pad1[4];
    unsigned char fadeFlag;
    void SetFade(float alpha, bool flag);
};

// FUNCTION: 0x00695060
void CCObject::SetFade(float alpha, bool flag)
{
    fadeValue = alpha;
    fadeFlag = flag;
}
