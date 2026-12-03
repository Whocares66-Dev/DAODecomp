#include "AddInDisableMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AddInDisableMessage::s_classInfo = {-1, 0};
unsigned int AddInDisableMessage::GetType::s_guard;

// From src/Messaging/0x00722B90_AddInDisableMessage_Create.cpp
// FUNCTION: 0x00722B90
void *AddInDisableMessage::Create()
{
    return new AddInDisableMessage();
}

// From src/Messaging/0x00723060_AddInDisableMessage_GetType.cpp
// FUNCTION: 0x00723060
void *AddInDisableMessage::GetType()
{
    if ((AddInDisableMessage::GetType::s_guard & 1) == 0)
    {
        AddInDisableMessage::GetType::s_guard = AddInDisableMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00723090_AddInDisableMessage_Clone.cpp
// FUNCTION: 0x00723090
void *AddInDisableMessage::Clone()
{
    return new AddInDisableMessage(*this);
}

// From src/Messaging/0x00723100_AddInDisableMessage_InitType.cpp
// FUNCTION: 0x00723100
void AddInDisableMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00723120_AddInDisableMessage_GetName.cpp
// FUNCTION: 0x00723120
void *AddInDisableMessage::GetName()
{
    static ECBase::ECString s_name(L"AddInDisableMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AddInDisableMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&contentIndex);
}
