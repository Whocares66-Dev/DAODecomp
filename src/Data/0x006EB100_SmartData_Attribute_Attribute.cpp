class JournalEntry;
#include "SmartData/Attribute.h"

// FUNCTION: 0x006EB100
template <>
SmartData::Attribute<JournalEntry*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(JournalEntry* const& value) : InternalStorage<JournalEntry*>(value) {}
