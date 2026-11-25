#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
// FUNCTION: 0x007AF0A0
void ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::Resize(unsigned int count)
{
    this->std::vector<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::resize(count, SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>(0));
}
