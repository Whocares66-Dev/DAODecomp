class PlotGroup;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006F6C20
template<>
SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<PlotGroup*>>(other.value) {}
