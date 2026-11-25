namespace GUI {
class DragData {};
}
#include "SmartData/Attribute.h"

// FUNCTION: 0x006A4650
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value) : InternalStorage<GUI::DragData*>(value) {}
