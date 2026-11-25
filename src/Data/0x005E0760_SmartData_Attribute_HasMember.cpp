#include "Stub.h"

namespace ECBase {
template <class T>
class ECDynArray {};
}

#include "SmartData/Attribute.h"

// FUNCTION: 0x005E0760
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int index)
{
    int* p = (int*)this->GetValueAddress();
    return index < (p[1] == 0 ? 0u : (unsigned int)((p[2] - p[1]) >> 4));
}
