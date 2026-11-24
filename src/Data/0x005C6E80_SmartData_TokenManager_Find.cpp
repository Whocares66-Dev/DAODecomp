#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C6E80
SmartData::IAttribute* SmartData::TokenManager::Find(const ECBase::ECString& path, std::vector<IAttribute*>* trail)
{
    return ResolvePath(TokenPath(path, 0x2e), trail);
}
