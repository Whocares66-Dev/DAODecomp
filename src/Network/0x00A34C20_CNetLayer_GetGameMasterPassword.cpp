

#include "ECBase/ECString.h"
extern ECBase::ECString g_emptyString;

#define DAOH_NOUNION
#include <CNetLayer.h>

// FUNCTION: 0x00A34C20
void* CNetLayer::GetGameMasterPassword()
{
    void* result = &g_emptyString;
    if (sessionOpen != 0)
        result = &gameMasterPassword;
    return result;
}
