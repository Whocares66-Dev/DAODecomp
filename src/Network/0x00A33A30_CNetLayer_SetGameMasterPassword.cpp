// Candidate for 0x00A33A30 CNetLayer::SetGameMasterPassword.



#define DAOH_HAS_std_wstring
#include <CNetLayer.h>

template<> std::wstring& std::basic_string<wchar_t>::operator=(const wchar_t*);

// FUNCTION: 0x00A33A30
int CNetLayer::SetGameMasterPassword(const wchar_t* password)
{
    if (sessionOpen == 0)
        return 0;
    gameMasterPassword = password;
    return 1;
}
