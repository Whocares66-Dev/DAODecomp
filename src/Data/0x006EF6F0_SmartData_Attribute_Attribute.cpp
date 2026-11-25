#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
template<> void std::vector<void*>::_Tidy() throw();
inline SmartData::IAttribute::~IAttribute() {}
class ChanterEntry;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006EF6F0
template<>
SmartData::Attribute<ECBase::ECDynArray<ChanterEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
