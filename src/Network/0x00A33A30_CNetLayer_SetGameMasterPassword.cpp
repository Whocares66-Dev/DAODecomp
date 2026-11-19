// Candidate for 0x00A33A30 CNetLayer::SetGameMasterPassword.

namespace std {
class wstring {
public:
    wstring& operator=(const wchar_t* s);
};
}

#define DAOH_HAS_std_wstring
#include <CNetLayer.h>

// FUNCTION: 0x00A33A30
int CNetLayer::SetGameMasterPassword(const wchar_t* password)
{
    if (sessionOpen == 0)
        return 0;
    gameMasterPassword = password;
    return 1;
}
