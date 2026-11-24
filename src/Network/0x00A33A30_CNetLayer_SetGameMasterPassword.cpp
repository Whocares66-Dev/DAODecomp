// Candidate for 0x00A33A30 CNetLayer::SetGameMasterPassword.



#include <CNetLayer.h>


// FUNCTION: 0x00A33A30
int CNetLayer::SetGameMasterPassword(const ECBase::ECString& password)
{
    if (sessionOpen == 0)
        return 0;
    gameMasterPassword = password;
    return 1;
}
