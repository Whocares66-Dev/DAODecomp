namespace GUI {
class DragData {};
}
#include "SmartData/Attribute.h"

// FUNCTION: 0x004A9730
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value) : InternalStorage<GUI::DragData*>(value) {}
