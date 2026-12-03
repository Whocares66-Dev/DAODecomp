// The original translation unit of the object 0x0077F220..0x0077F300 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "LeftThumbstickMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo LeftThumbstickMessage::s_classInfo = {-1, 0};

unsigned int LeftThumbstickMessage::GetType::s_guard;

// From src/Messaging/0x0077F220_LeftThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F220
void *LeftThumbstickMessage::Clone()
{
    return new LeftThumbstickMessage(*this);
}

// From src/Messaging/0x0077F290_LeftThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F290
void *LeftThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"LeftThumbstickMessage");
    return &s_name;
}
