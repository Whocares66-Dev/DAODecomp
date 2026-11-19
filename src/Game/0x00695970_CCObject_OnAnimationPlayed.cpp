// Candidate for 0x00695970 CCObject::OnAnimationPlayed. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    char pad0[0x250];
    unsigned char unusedFlag250;
    void OnAnimationPlayed();
};

// FUNCTION: 0x00695970
void CCObject::OnAnimationPlayed()
{
    unusedFlag250 = 0;
}
