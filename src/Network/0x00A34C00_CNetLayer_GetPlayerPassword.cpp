

#include "ECBase/ECString.h"
extern ECBase::ECString g_emptyString;

#include <CNetLayer.h>

// FUNCTION: 0x00A34C00
void* CNetLayer::GetPlayerPassword()
{
    ECBase::ECString* result = &g_emptyString;
    if (sessionOpen != 0)
        result = &playerPassword;
    return result;
}
