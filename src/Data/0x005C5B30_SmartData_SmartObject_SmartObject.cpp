#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C5B30
SmartData::SmartObject::~SmartObject()
{
    unsigned int hash = TokenManager::Get()->FindKeyOfObject(this);
    if (hash != 0xffffffff) {
        TokenManager::Get()->ClearObject(hash);
    }
}
