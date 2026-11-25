class SaveFileInfo;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006CF390
template<>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<SaveFileInfo*> const& value) : InternalStorage<ECBase::ECDynArray<SaveFileInfo*>>(value) {}
