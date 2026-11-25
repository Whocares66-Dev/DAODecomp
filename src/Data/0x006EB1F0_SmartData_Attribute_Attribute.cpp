#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// Keep the verified header's minimal vector separate from the STL in IAttribute.h.
class ChanterBoard;

namespace Messages {

}
#include "SmartData/Attribute.h"

// FUNCTION: 0x006EB1F0
template<>
SmartData::Attribute<ChanterBoard*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
