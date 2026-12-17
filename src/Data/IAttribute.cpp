#include "SmartData/IAttribute.h"

// Folded in the exe with the other slot-0 tail calls (0x006796E0).
SmartData::IAttribute *SmartData::IAttribute::CallVirtualSlot0(unsigned int token)
{
    return FindMember(token);
}
