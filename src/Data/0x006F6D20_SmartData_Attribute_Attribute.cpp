class CCObject;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006F6D20
template<>
SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<CCObject*>>(other.value) {}
