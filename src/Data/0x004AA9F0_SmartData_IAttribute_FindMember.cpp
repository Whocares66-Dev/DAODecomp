// Candidate for 0x004AA9F0 SmartData::IAttribute::FindMember. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
extern int g_nullAttribute;

class IAttribute {
public:
    void* FindMember(unsigned int token);
};
}

// FUNCTION: 0x004AA9F0
void* SmartData::IAttribute::FindMember(unsigned int token)
{
    return &SmartData::g_nullAttribute;
}
