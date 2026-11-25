#include "ECBase/ECString.h"
#include "SmartData/ExternalStorage.h"
#include "SmartData/Attribute.h"

inline SmartData::IAttribute::~IAttribute() {}

// FUNCTION: 0x00696950
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}