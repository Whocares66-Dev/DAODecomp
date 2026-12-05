// The original translation unit of the object 0x00722B10..0x00723060 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "AddInEnableMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "AddInDisableMessage.h"
#include "AddInDetailsMessage.h"
#include "AddInStatusMessage.h"
#include "GoToRedeemCodeMessage.h"
#include "GUIPRCDialogResultMessage.h"

Messages::ClassInfo AddInEnableMessage::s_classInfo = {-1, 0};

unsigned int AddInEnableMessage::GetType::s_guard;

// From src/Messaging/0x00722B10_AddInEnableMessage_Create.cpp
// FUNCTION: 0x00722B10
void *AddInEnableMessage::Create()
{
    return new AddInEnableMessage();
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AddInEnableMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&contentIndex);
}

// From src/Messaging/0x00722B90_AddInDisableMessage_Create.cpp
// FUNCTION: 0x00722B90
void *AddInDisableMessage::Create()
{
    return new AddInDisableMessage();
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AddInDisableMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&contentIndex);
}

// From src/Messaging/0x00722C10_AddInDetailsMessage_Create.cpp
// FUNCTION: 0x00722C10
void *AddInDetailsMessage::Create()
{
    return new AddInDetailsMessage();
}

// From src/Messaging/0x00722C80_AddInStatusMessage_Create.cpp
// FUNCTION: 0x00722C80
void *AddInStatusMessage::Create()
{
    return new AddInStatusMessage();
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void AddInStatusMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

// From src/Messaging/0x00722CF0_GoToRedeemCodeMessage_Create.cpp
// FUNCTION: 0x00722CF0
void *GoToRedeemCodeMessage::Create()
{
    return new GoToRedeemCodeMessage();
}

// From src/Messaging/0x00722D50_GUIPRCDialogResultMessage_Create.cpp
// FUNCTION: 0x00722D50
void *GUIPRCDialogResultMessage::Create()
{
    return new GUIPRCDialogResultMessage();
}

// the exe folds this body with 0x00609010
void GUIPRCDialogResultMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&dialogChoice);
    input->ReadInt32(&contentIndex);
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
