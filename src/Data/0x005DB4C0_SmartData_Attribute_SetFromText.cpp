#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
class ModuleInfo;

// FUNCTION: 0x005DB4C0
template <>
void SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<ModuleInfo*> value(*GetValueAddress());
    ArrayFromText(text, &value);
    Set(value);
}
