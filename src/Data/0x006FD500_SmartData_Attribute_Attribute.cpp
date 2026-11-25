class ArmyInfo;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006FD500
template<>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<ArmyInfo*> const& value) : InternalStorage<ECBase::ECDynArray<ArmyInfo*>>(value) {}
