#include "PCH/GUIPCH.h"
#include "GUIDialogResultMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"
#include "Messages/DataStream.h"
#include "LoadModuleSkipUnauthorizedMessage.h"

Messages::ClassInfo GUIDialogResultMessage::s_classInfo = {-1, 0};
unsigned int GUIDialogResultMessage::GetType::s_guard;

// FUNCTION: 0x005D4880
GUIDialogResultMessage::GUIDialogResultMessage() : result(0)
{
}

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

// FUNCTION: 0x005D4910
void GUIDialogResultMessage::InitType()
{
    if ((GUIDialogResultMessage::GetType::s_guard & 1) == 0)
    {
        GUIDialogResultMessage::GetType::s_guard = GUIDialogResultMessage::GetType::s_guard | 1;
        GUIDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x005D4930
GUIDialogResultMessage::GUIDialogResultMessage(const GUIDialogResultMessage &other)
    : Messages::Message(other), result(other.result), text(other.text)
{
}

// FUNCTION: 0x005D4AC0
void *GUIDialogResultMessage::Create()
{
    return new GUIDialogResultMessage();
}

// FUNCTION: 0x005D4B30
void *LoadModuleSkipUnauthorizedMessage::Create()
{
    return new LoadModuleSkipUnauthorizedMessage();
}

// FUNCTION: 0x005D6110
void *GUIDialogResultMessage::Clone()
{
    return new GUIDialogResultMessage(*this);
}

// FUNCTION: 0x005D6180
void *GUIDialogResultMessage::GetName()
{
    static ECBase::ECString s_name(L"GUIDialogResultMessage");
    return &s_name;
}

// the exe folds this body with 0x0061A920
void GUIDialogResultMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&result);
    input->ReadString(&text);
}
