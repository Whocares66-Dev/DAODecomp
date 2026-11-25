#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute does not use hash_map. Its legacy dependency conflicts with
#include "SmartData/Attribute.h"

// FUNCTION: 0x004A9770
template<>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
