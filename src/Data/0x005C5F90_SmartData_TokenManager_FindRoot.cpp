#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C5F90
void* SmartData::TokenManager::FindRoot(unsigned int key)
{
    void* (IAttribute::*find)(unsigned int) = &IAttribute::FindMember;
    return (tokens.*find)(key);
}
