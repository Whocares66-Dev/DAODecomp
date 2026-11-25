namespace ECBase { class ECString; }
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x005DD870
void* ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::GetAt(unsigned int index)
{
    if (index < size()) return &(*this)[index];
    return &s_default;
}
