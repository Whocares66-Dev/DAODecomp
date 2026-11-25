#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C7470
SmartData::TokenManager::TokenManager()
    : tokens(ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >()), lookups(0)
{
    lookups.push_back(&tokens);
}
