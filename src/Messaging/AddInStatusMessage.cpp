#include "AddInStatusMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AddInStatusMessage::s_classInfo = {-1, 0};
unsigned int AddInStatusMessage::GetType::s_guard;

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
    if ((AddInStatusMessage::GetType::s_guard & 1) == 0)
    {
        AddInStatusMessage::GetType::s_guard = AddInStatusMessage::GetType::s_guard | 1;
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

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void AddInStatusMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
