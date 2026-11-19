// Candidate for 0x00403500 SmartData::IAttribute::GetMemberName. Check: python tools/daocheck.py <this file>

extern int g_emptyString;

namespace SmartData {
class IAttribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x00403500
void* SmartData::IAttribute::GetMemberName(unsigned int key)
{
    return &g_emptyString;
}
