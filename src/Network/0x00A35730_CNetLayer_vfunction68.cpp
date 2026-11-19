// Candidate for 0x00A35730 CNetLayer::vfunction68. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayer {
public:
    unsigned short vfunction68();
private:
    int pad0[0x10C90];
    unsigned short field43240;
};

// FUNCTION: 0x00A35730
unsigned short CNetLayer::vfunction68()
{
    return field43240;
}
