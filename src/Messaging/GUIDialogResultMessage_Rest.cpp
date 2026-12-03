#include "GUIDialogResultMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo GUIDialogResultMessage::s_classInfo = {-1, 0};
unsigned int GUIDialogResultMessage::GetType::s_guard;

// From
// src/Messaging/0x005D4880_GUIDialogResultMessage_GUIDialogResultMessage.cpp
// FUNCTION: 0x005D4880
GUIDialogResultMessage::GUIDialogResultMessage() : result(0)
{
}

// From src/Messaging/0x005D48E0_GUIDialogResultMessage_GetType.cpp
// FUNCTION: 0x005D48E0
void *GUIDialogResultMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D4910_GUIDialogResultMessage_InitType.cpp
// FUNCTION: 0x005D4910
void GUIDialogResultMessage::InitType()
{
    if ((GUIDialogResultMessage::GetType::s_guard & 1) == 0)
    {
        GUIDialogResultMessage::GetType::s_guard = GUIDialogResultMessage::GetType::s_guard | 1;
        GUIDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x005D4930_GUIDialogResultMessage_GUIDialogResultMessage_constGUIDialogResultMessage.cpp
// FUNCTION: 0x005D4930
GUIDialogResultMessage::GUIDialogResultMessage(const GUIDialogResultMessage &other)
    : Messages::Message(other), result(other.result), text(other.text)
{
}

// From src/Messaging/0x005D6110_GUIDialogResultMessage_Clone.cpp
// FUNCTION: 0x005D6110
void *GUIDialogResultMessage::Clone()
{
    return new GUIDialogResultMessage(*this);
}

// From src/Messaging/0x005D6180_GUIDialogResultMessage_GetName.cpp
// FUNCTION: 0x005D6180
void *GUIDialogResultMessage::GetName()
{
    static ECBase::ECString s_name(L"GUIDialogResultMessage");
    return &s_name;
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x0061A920
void GUIDialogResultMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&result);
    input->ReadString(&text);
}
