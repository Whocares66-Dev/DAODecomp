#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// Keep the legacy observable vector layout separate from the VC8 STL.
class CCCreature;

namespace Messages {

}
#include "SmartData/Attribute.h"

// FUNCTION: 0x0072A530
template<>
SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
