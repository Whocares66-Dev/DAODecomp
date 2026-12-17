#include "SmartData/IAttribute.h"

// Shared read-only tag returned by IAttribute::GetTypeTag and its folded overrides.
extern const int DAT_00AFFD3C = 0;

// Folded in the exe with the other slot-0 tail calls (0x006796E0).
SmartData::IAttribute *SmartData::IAttribute::CallVirtualSlot0(unsigned int token)
{
    return FindMember(token);
}
