#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"

namespace GUI { class DragData; }

// FUNCTION: 0x006BFAE0
template <>
void* SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    ECBase::ECString::AssignInt((int)Get(), (ECBase::ECString*)out);
    return out;
}