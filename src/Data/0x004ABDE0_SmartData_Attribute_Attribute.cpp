#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// Retain the original potentially-throwing cleanup ABI.
#define throw(...)
#undef throw

namespace AbilityInstance_ns {}
class AbilityInstance;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x004ABDE0
template<>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
