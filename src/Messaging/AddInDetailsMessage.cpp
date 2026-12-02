#include "AddInDetailsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AddInDetailsMessage::s_classInfo = {-1, 0};
unsigned int AddInDetailsMessage::GetType::s_guard;

// From src/Messaging/0x007228A0_AddInDetailsMessage_AddInDetailsMessage.cpp
// FUNCTION: 0x007228A0
AddInDetailsMessage::AddInDetailsMessage()
{
}

// From
// src/Messaging/0x00722900_AddInDetailsMessage_AddInDetailsMessage_constAddInDetailsMessage.cpp
// FUNCTION: 0x00722900
AddInDetailsMessage::AddInDetailsMessage(const AddInDetailsMessage &other) : Messages::Message(other), name(other.name)
{
}

// From src/Messaging/0x00722C10_AddInDetailsMessage_Create.cpp
// FUNCTION: 0x00722C10
void *AddInDetailsMessage::Create()
{
    return new AddInDetailsMessage();
}

// From src/Messaging/0x00723190_AddInDetailsMessage_GetType.cpp
// FUNCTION: 0x00723190
void *AddInDetailsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007231C0_AddInDetailsMessage_Clone.cpp
// FUNCTION: 0x007231C0
void *AddInDetailsMessage::Clone()
{
    return new AddInDetailsMessage(*this);
}

// From src/Messaging/0x00723230_AddInDetailsMessage_InitType.cpp
// FUNCTION: 0x00723230
void AddInDetailsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00723250_AddInDetailsMessage_GetName.cpp
// FUNCTION: 0x00723250
void *AddInDetailsMessage::GetName()
{
    static ECBase::ECString s_name(L"AddInDetailsMessage");
    return &s_name;
}
