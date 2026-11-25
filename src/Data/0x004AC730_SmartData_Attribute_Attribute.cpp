#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x004AC730
template <>
SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<ECBase::ECString>& value) : InternalStorage<ECBase::ECDynArray<ECBase::ECString> >(value) {}
