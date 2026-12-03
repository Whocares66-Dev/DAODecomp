#include "AddInDetailsMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo AddInDetailsMessage::s_classInfo = {-1, 0};
unsigned int AddInDetailsMessage::GetType::s_guard;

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
    if ((AddInDetailsMessage::GetType::s_guard & 1) == 0)
    {
        AddInDetailsMessage::GetType::s_guard = AddInDetailsMessage::GetType::s_guard | 1;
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

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void AddInDetailsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
