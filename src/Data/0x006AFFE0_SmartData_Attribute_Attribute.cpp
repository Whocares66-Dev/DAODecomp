#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

inline SmartData::IAttribute::~IAttribute() {}

typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttribute;

// FUNCTION: 0x006AFFE0
template <>
SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}