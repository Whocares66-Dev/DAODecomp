#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

namespace SmartData {
// no header declares it: the text parser of array attributes, one instantiation per array type (cdecl)
template <class T> void ArrayFromText(void* text, T& values);
}
// out of line in the exe (0x005E3560): declared only, so the element needs no default constructor here
template <> ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::ECDynArray(unsigned int count);

// FUNCTION: 0x005E3C10
template <>
void SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > >(void* text, ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >& values)
{
    values = ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0);
}
