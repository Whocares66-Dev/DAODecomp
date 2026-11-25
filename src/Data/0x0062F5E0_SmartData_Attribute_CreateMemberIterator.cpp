#include "CCCreature.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0062F5E0
template <>
void* SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    CCCreature* creature = this->value;
    if (creature != 0) {
        return static_cast<SmartData::SmartObject*>(creature)->CreateMemberIterator();
    }
    return 0;
}
