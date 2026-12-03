// The original translation unit of the object 0x0077E180..0x0077E260 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "UserTogglePauseMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UserTogglePauseMessage::s_classInfo = {-1, 0};

unsigned int UserTogglePauseMessage::GetType::s_guard;

// From src/Messaging/0x0077E180_UserTogglePauseMessage_Clone.cpp
// FUNCTION: 0x0077E180
void *UserTogglePauseMessage::Clone()
{
    return new UserTogglePauseMessage(*this);
}

// From src/Messaging/0x0077E1F0_UserTogglePauseMessage_GetName.cpp
// FUNCTION: 0x0077E1F0
void *UserTogglePauseMessage::GetName()
{
    static ECBase::ECString s_name(L"UserTogglePauseMessage");
    return &s_name;
}
