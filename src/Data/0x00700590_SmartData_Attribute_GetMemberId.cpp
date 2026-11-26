#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "SmartData/ObserverNotification.h"
class CCCreature {};
namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    void* Get();
    int GetMemberId(void* name);
};
}

// FUNCTION: 0x00700590
template <>
int SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void* name)
{
    char* g = (char*)Get();
    if (g != 0)
        return ((IAttribute*)(g + 0x34))->GetMemberId(name);
    return 0;
}
