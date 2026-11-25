#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C6710
void SmartData::TokenManager::ClearObject(unsigned int hash)
{
    IAttribute* object = *tokens.GetValueAddress()->Find(hash);
    if (object != 0) {
        RemoveRoot(hash);
        delete object;
    }
}
