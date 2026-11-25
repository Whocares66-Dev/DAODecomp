// IAttribute does not use hash_map; its transitive STL include conflicts with
#include "SmartData/Attribute.h"

// FUNCTION: 0x00735820
template<>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(unsigned char const& value) : InternalStorage<unsigned char>(value) {}
