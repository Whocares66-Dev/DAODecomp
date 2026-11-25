#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C5F80
void SmartData::TokenManager::RemoveRoot(unsigned int key)
{
    tokens.RemoveMember(key);
}
