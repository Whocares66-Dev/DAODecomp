#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

inline SmartData::IAttribute::~IAttribute() {}

namespace AbilityInstance_ns {}
class AbilityInstance;









// FUNCTION: 0x0076A100
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
