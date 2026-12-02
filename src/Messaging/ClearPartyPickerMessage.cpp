#include "ClearPartyPickerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ClearPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ClearPartyPickerMessage::GetType::s_guard;

// From src/Messaging/0x007798B0_ClearPartyPickerMessage_Create.cpp
// FUNCTION: 0x007798B0
void *ClearPartyPickerMessage::Create()
{
    return new ClearPartyPickerMessage();
}

// From src/Messaging/0x0077FF60_ClearPartyPickerMessage_Clone.cpp
// FUNCTION: 0x0077FF60
void *ClearPartyPickerMessage::Clone()
{
    return new ClearPartyPickerMessage(*this);
}

// From src/Messaging/0x0077FFD0_ClearPartyPickerMessage_GetName.cpp
// FUNCTION: 0x0077FFD0
void *ClearPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearPartyPickerMessage");
    return &s_name;
}
