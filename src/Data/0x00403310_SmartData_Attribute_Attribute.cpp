#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

namespace AbilityInstance_ns {}
class AbilityInstance;

namespace SmartData {

inline IAttribute::~IAttribute() {}

}





// FUNCTION: 0x00403310
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
