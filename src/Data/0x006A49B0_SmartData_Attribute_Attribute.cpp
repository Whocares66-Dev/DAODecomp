#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute does not use hash_map; avoid its transitive vector definition,
namespace Messages {

}

class CCCreatureStats;
#include "SmartData/Attribute.h"

// FUNCTION: 0x006A49B0
template<>
SmartData::Attribute<CCCreatureStats*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
