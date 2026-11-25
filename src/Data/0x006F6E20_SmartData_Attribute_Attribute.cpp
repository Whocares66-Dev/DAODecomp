class ConversationRecord;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006F6E20
template<>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<ConversationRecord*>>(other.value) {}
