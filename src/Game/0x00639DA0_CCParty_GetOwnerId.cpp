// Candidate for 0x00639DA0 CCParty::GetOwnerId. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCParty {
public:
    unsigned int GetOwnerId();
};

// FUNCTION: 0x00639DA0
unsigned int CCParty::GetOwnerId()
{
    return ((SmartData::Attribute*)((char*)this - 0x6C))->Get();
}
