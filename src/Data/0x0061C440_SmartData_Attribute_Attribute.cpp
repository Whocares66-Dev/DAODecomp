class GUIISOEntry;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0061C440
template<>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUIISOEntry*> const& value) : InternalStorage<ECBase::ECDynArray<GUIISOEntry*>>(value) {}
