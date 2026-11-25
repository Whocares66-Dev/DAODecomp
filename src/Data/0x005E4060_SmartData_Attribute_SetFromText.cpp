#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

namespace SmartData {
// no header declares it: the text parser of array attributes, one instantiation per array type (cdecl)
template <class T> void ArrayFromText(void* text, T& values);
}

// FUNCTION: 0x005E4060
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, values);
    Set(values);
}
