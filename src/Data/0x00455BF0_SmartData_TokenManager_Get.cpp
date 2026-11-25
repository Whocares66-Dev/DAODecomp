#include "SmartData/Attribute.h"
#include "SmartData/TokenManager.h"
extern SmartData::TokenManager* g_tokenManager;

// FUNCTION: 0x00455BF0
SmartData::TokenManager* SmartData::TokenManager::Get()
{
    if (g_tokenManager == 0) {
        g_tokenManager = new TokenManager();
    }
    return g_tokenManager;
}
