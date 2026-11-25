#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute uses no hash_map declarations; its legacy dependency conflicts
#include "SmartData/Attribute.h"

// FUNCTION: 0x006EB030
template<>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
