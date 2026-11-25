#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// pulled in by IAttribute's hash_map dependency.
#include "SmartData/Attribute.h"

// FUNCTION: 0x005D6330
template<>
SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
