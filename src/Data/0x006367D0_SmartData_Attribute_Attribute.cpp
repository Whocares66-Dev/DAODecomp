class CCCreature;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006367D0
template<>
SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<CCCreature*> const& value) : InternalStorage<ECBase::ECDynArray<CCCreature*>>(value) {}
