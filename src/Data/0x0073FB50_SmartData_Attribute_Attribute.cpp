#include "Money.h"
#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute does not use hash_map; avoid pulling in a second vector definition.
#include "SmartData/Attribute.h"

// FUNCTION: 0x0073FB50
template<>
SmartData::Attribute<Money*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
