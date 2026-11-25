class ClassRank;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006B3D00
template<>
SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<ClassRank*> const& value) : InternalStorage<ECBase::ECDynArray<ClassRank*>>(value) {}
