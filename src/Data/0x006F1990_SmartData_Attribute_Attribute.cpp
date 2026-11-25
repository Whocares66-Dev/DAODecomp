class CodexGroup;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006F1990
template<>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<CodexGroup*> const& value) : InternalStorage<ECBase::ECDynArray<CodexGroup*>>(value) {}
