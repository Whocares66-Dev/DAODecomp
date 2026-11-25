// IAttribute does not use hash_map; avoid its conflicting STL vector declaration.

class CCreatureAttribute;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006B3C80
template <>
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<CCreatureAttribute*> const& value) : InternalStorage<ECBase::ECDynArray<CCreatureAttribute*>>(value) {}
