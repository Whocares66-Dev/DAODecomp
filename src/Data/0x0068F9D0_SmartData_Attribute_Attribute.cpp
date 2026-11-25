class Response;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0068F9D0
template<>
SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<Response*> const& value) : InternalStorage<ECBase::ECDynArray<Response*>>(value) {}
