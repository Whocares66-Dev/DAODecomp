#include "AddInStatusMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AddInStatusMessage::s_classInfo = {-1, 0};
unsigned int AddInStatusMessage::GetType::s_guard;

// From src/Messaging/0x007229D0_AddInStatusMessage_AddInStatusMessage.cpp
// FUNCTION: 0x007229D0
AddInStatusMessage::AddInStatusMessage()
{
}

// From
// src/Messaging/0x00722A30_AddInStatusMessage_AddInStatusMessage_constAddInStatusMessage.cpp
// FUNCTION: 0x00722A30
AddInStatusMessage::AddInStatusMessage(const AddInStatusMessage &other) : Messages::Message(other), name(other.name)
{
}

// From src/Messaging/0x00722C80_AddInStatusMessage_Create.cpp
// FUNCTION: 0x00722C80
void *AddInStatusMessage::Create()
{
    return new AddInStatusMessage();
}

// From src/Messaging/0x007232E0_AddInStatusMessage_GetType.cpp
// FUNCTION: 0x007232E0
void *AddInStatusMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00723310_AddInStatusMessage_Clone.cpp
// FUNCTION: 0x00723310
void *AddInStatusMessage::Clone()
{
    return new AddInStatusMessage(*this);
}

// From src/Messaging/0x00723380_AddInStatusMessage_InitType.cpp
// FUNCTION: 0x00723380
void AddInStatusMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007233A0_AddInStatusMessage_GetName.cpp
// FUNCTION: 0x007233A0
void *AddInStatusMessage::GetName()
{
    static ECBase::ECString s_name(L"AddInStatusMessage");
    return &s_name;
}
