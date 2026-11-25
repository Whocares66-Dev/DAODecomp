#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
template<> void std::vector<void*>::_Tidy() throw();
inline SmartData::IAttribute::~IAttribute() {}
class PRCOffer;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x004ABBC0
template<>
SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
