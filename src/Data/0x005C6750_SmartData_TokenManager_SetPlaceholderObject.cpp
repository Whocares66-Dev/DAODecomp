#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C6750
void SmartData::TokenManager::SetPlaceholderObject(unsigned int key)
{
    SetObject(key, &placeholder);
}
