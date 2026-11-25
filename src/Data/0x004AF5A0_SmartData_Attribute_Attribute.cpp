#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class PRCInstalledContent;

// FUNCTION: 0x004AF5A0
template <>
SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<PRCInstalledContent*> >(other.value) {}
