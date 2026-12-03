#include "AddInEnableMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AddInEnableMessage::s_classInfo = {-1, 0};
unsigned int AddInEnableMessage::GetType::s_guard;

// From src/Messaging/0x00722B10_AddInEnableMessage_Create.cpp
// FUNCTION: 0x00722B10
void *AddInEnableMessage::Create()
{
    return new AddInEnableMessage();
}

// From src/Messaging/0x00722F30_AddInEnableMessage_GetType.cpp
// FUNCTION: 0x00722F30
void *AddInEnableMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00722F60_AddInEnableMessage_Clone.cpp
// FUNCTION: 0x00722F60
void *AddInEnableMessage::Clone()
{
    return new AddInEnableMessage(*this);
}

// From src/Messaging/0x00722FD0_AddInEnableMessage_InitType.cpp
// FUNCTION: 0x00722FD0
void AddInEnableMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00722FF0_AddInEnableMessage_GetName.cpp
// FUNCTION: 0x00722FF0
void *AddInEnableMessage::GetName()
{
    static ECBase::ECString s_name(L"AddInEnableMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AddInEnableMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&contentIndex);
}
