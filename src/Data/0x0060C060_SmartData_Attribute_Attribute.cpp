#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
namespace Messages {

}

namespace GUI {
class DragData {};
}
#include "SmartData/Attribute.h"

// FUNCTION: 0x0060C060
template<>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
