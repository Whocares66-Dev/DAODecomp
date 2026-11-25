namespace GUI {
class DragData {};
}
#include "SmartData/Attribute.h"

// FUNCTION: 0x0073F920
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value) : InternalStorage<GUI::DragData*>(value) {}
