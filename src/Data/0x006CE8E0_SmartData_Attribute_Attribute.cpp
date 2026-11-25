class HeroInfo;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006CE8E0
template<>
SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<HeroInfo*> const& value) : InternalStorage<ECBase::ECDynArray<HeroInfo*>>(value) {}
