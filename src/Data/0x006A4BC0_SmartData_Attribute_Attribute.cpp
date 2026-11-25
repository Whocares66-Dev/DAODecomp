#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute has no hash_map usage; avoid its legacy dependency conflicting

class PartyTactics;

namespace Messages {

}
#include "SmartData/Attribute.h"

// FUNCTION: 0x006A4BC0
template<>
SmartData::Attribute<PartyTactics*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
