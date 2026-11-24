

#include <CNetLayer.h>


// FUNCTION: 0x00A33A00
int CNetLayer::SetPlayerPassword(const ECBase::ECString& password)
{
    if (sessionOpen == 0)
        return 0;
    playerPassword = password;
    return 1;
}
