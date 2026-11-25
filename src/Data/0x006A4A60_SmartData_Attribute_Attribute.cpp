#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute has no hash-map members; avoid importing an incompatible vector
// definition through its unused hash_map dependency.
#define RC_INVOKED
#undef RC_INVOKED
namespace Messages {

}

class Equipment;
#include "SmartData/Attribute.h"

// FUNCTION: 0x006A4A60
template<>
SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
