#include "GUIPRCDialogResultMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUIPRCDialogResultMessage::s_classInfo = {-1, 0};
unsigned int GUIPRCDialogResultMessage::GetType::s_guard;

// From src/Messaging/0x00722D50_GUIPRCDialogResultMessage_Create.cpp
// FUNCTION: 0x00722D50
void *GUIPRCDialogResultMessage::Create()
{
    return new GUIPRCDialogResultMessage();
}

// From src/Messaging/0x00723410_GUIPRCDialogResultMessage_GetType.cpp
// FUNCTION: 0x00723410
void *GUIPRCDialogResultMessage::GetType()
{
    if ((GUIPRCDialogResultMessage::GetType::s_guard & 1) == 0)
    {
        GUIPRCDialogResultMessage::GetType::s_guard = GUIPRCDialogResultMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00723440_GUIPRCDialogResultMessage_Clone.cpp
// FUNCTION: 0x00723440
void *GUIPRCDialogResultMessage::Clone()
{
    return new GUIPRCDialogResultMessage(*this);
}

// From src/Messaging/0x007234B0_GUIPRCDialogResultMessage_InitType.cpp
// FUNCTION: 0x007234B0
void GUIPRCDialogResultMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007234D0_GUIPRCDialogResultMessage_GetName.cpp
// FUNCTION: 0x007234D0
void *GUIPRCDialogResultMessage::GetName()
{
    static ECBase::ECString s_name(L"GUIPRCDialogResultMessage");
    return &s_name;
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x00609010
void GUIPRCDialogResultMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&dialogChoice);
    input->ReadInt32(&contentIndex);
}
