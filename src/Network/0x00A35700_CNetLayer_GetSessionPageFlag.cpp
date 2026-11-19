// Candidate for 0x00A35700 CNetLayer::GetSessionPageFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayer {
public:
    unsigned int GetSessionPageFlag(unsigned int page);
private:
    int pad0[0x431a4 / 4];
    int sessionPageFlags[4];
};

// FUNCTION: 0x00A35700
unsigned int CNetLayer::GetSessionPageFlag(unsigned int page)
{
    return sessionPageFlags[page];
}
