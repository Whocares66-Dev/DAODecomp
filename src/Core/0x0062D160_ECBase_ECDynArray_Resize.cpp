#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
struct AbilityInstance;





// FUNCTION: 0x0062D160
void ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::Resize(unsigned int count)
{
    AbilityInstance* zero = 0;
    this->std::vector<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::resize(count, zero);
}
