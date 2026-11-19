namespace std {
class wstring {
public:
    int pad[7];
};
}

extern std::wstring g_emptyString;

#define DAOH_HAS_std_wstring
#include <CNetLayer.h>

// FUNCTION: 0x00A34C00
void* CNetLayer::GetPlayerPassword()
{
    std::wstring* result = &g_emptyString;
    if (sessionOpen != 0)
        result = &playerPassword;
    return result;
}
