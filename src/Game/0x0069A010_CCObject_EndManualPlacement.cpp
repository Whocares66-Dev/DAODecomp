// Candidate for 0x0069A010 CCObject::EndManualPlacement. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    int pad0[264];                 // 0x000-0x41F
    unsigned char manualPlacement; // 0x420
    void EndManualPlacement();
};

// FUNCTION: 0x0069A010
void CCObject::EndManualPlacement()
{
    this->manualPlacement = 0;
}
