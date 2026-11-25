class PRCInstalledContent;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x004AC900
template<>
SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<PRCInstalledContent*> const& value) : InternalStorage<ECBase::ECDynArray<PRCInstalledContent*>>(value) {}
