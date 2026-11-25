class Money {
public:
    int pad[1];
};
#include "SmartData/Attribute.h"

// FUNCTION: 0x0073F9E0
template <>
SmartData::Attribute<Money*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(Money* const& value) : InternalStorage<Money*>(value) {}
