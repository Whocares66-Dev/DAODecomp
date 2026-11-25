#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C6230
SmartData::SmartObject* SmartData::TokenManager::GetObject(unsigned int key)
{
    return ((Attribute<SmartObject*, PointerMemberLookup>*)FindRoot(key))->Get();
}
