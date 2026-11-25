#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

inline SmartData::IAttribute::~IAttribute() {}

namespace AbilityInstance_ns {}
class AbilityInstance;



// Preserve the potentially throwing cleanup used by this vector instantiation.



// FUNCTION: 0x007B6690
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}


