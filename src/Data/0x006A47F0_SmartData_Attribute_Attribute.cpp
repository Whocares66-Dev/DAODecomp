#include "PartyTactics.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006A47F0
template <>
SmartData::Attribute<PartyTactics*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(PartyTactics* const& value) : InternalStorage<PartyTactics*>(value) {}
