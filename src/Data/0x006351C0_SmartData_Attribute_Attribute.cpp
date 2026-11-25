struct PartyPickerEntry;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006351C0
template<>
SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<PartyPickerEntry*> const& value) : InternalStorage<ECBase::ECDynArray<PartyPickerEntry*>>(value) {}
