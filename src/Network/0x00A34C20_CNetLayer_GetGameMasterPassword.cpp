namespace std {
class wstring {
public:
    int raw[7];
    ~wstring();
};
}

extern std::wstring g_emptyString;

#define DAOH_NOUNION
#define DAOH_HAS_std_wstring
#include <CNetLayer.h>

// FUNCTION: 0x00A34C20
void* CNetLayer::GetGameMasterPassword()
{
    void* result = &g_emptyString;
    if (sessionOpen != 0)
        result = &gameMasterPassword;
    return result;
}
