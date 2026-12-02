#include "RightThumbstickMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RightThumbstickMessage::s_classInfo = {-1, 0};
unsigned int RightThumbstickMessage::GetType::s_guard;

// From src/Messaging/0x00779080_RightThumbstickMessage_Create.cpp
// FUNCTION: 0x00779080
Messages::Message *RightThumbstickMessage::Create()
{
    return new RightThumbstickMessage();
}

// From src/Messaging/0x0077F300_RightThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F300
void *RightThumbstickMessage::Clone()
{
    return new RightThumbstickMessage(*this);
}

// From src/Messaging/0x0077F370_RightThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F370
void *RightThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"RightThumbstickMessage");
    return &s_name;
}
