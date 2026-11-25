class CodexGroup;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006F6CA0
template<>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<CodexGroup*>>(other.value) {}
