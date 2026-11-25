#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C5F70
void SmartData::TokenManager::SetRoot(unsigned int key, void* attribute)
{
    tokens.AddMember(key, attribute);
}
