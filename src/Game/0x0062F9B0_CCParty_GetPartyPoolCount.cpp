// Candidate for 0x0062F9B0 CCParty::GetPartyPoolCount. Check: python tools/daocheck.py <this file>

namespace Stub {
    struct PoolMembers {
        void* GetAddress_0xC();
    };
}

class CCParty {
public:
    int pad0[0x244 / 4];
    Stub::PoolMembers poolMembers;
    int GetPartyPoolCount();
};

// FUNCTION: 0x0062F9B0
int CCParty::GetPartyPoolCount()
{
    int* p = (int*)this->poolMembers.GetAddress_0xC();
    if (p[1] == 0) {
        return 0;
    }
    return (p[2] - p[1]) >> 2;
}
