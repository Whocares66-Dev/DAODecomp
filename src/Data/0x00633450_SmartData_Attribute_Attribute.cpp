#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include <vector>
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)

inline SmartData::IAttribute::~IAttribute() {}

namespace AbilityInstance_ns {}
class AbilityInstance;



// This element cleanup can propagate exceptions, as in the original instantiation.
template<> void std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::_Tidy() throw();
template <> std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::~vector();





// FUNCTION: 0x00633450
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}


