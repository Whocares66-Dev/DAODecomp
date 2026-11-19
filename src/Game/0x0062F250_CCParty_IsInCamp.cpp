// Candidate for 0x0062F250 CCParty::IsInCamp. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Stub {
class Byte {
public:
    bool GetByte_0xC();
};
}

class CCParty {
public:
    int pad0[0x2E0 / 4];
    bool inCamp;
    bool IsInCamp();
};

// FUNCTION: 0x0062F250
bool CCParty::IsInCamp()
{
    return ((Stub::Byte*)&this->inCamp)->GetByte_0xC();
}
