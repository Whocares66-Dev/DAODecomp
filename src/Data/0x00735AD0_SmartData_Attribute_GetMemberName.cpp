#include "SmartData/Attribute.h"
extern int g_emptyString;



// FUNCTION: 0x00735AD0
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    Get();
    return &g_emptyString;
}
