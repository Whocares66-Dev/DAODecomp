#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
template<> void std::vector<void*>::_Tidy() throw();
inline SmartData::IAttribute::~IAttribute() {}
class ArmyInfo;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006FD350
template<>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
