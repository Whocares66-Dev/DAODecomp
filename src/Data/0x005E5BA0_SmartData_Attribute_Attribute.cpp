// Keep the unused STL vector pulled in by hash_map separate from the verified vector declaration.
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x005E5BA0
template<>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<int> >>(other.value) {}
