// Candidate for 0x00A35720 CNetLayer::vfunction67. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayer {
public:
    void vfunction67(unsigned short value);
private:
    int pad0[0x43240 / 4];
    unsigned short unk43240;
};

// FUNCTION: 0x00A35720
void CNetLayer::vfunction67(unsigned short value)
{
    unk43240 = value;
}
