#include "PCH/GUIPCH.h"
#include "ScriptDialogResultMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ScriptDialogResultMessage::s_classInfo = {-1, 0};
unsigned int ScriptDialogResultMessage::GetType::s_guard;

#include "Messages/DataStream.h"

// From src/Messaging/0x00709080_ScriptDialogResultMessage_Create.cpp
// FUNCTION: 0x00709080
void *ScriptDialogResultMessage::Create()
{
    return new ScriptDialogResultMessage();
}

// From src/Messaging/0x00709100_ScriptDialogResultMessage_GetType.cpp
// FUNCTION: 0x00709100
void *ScriptDialogResultMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00709130_ScriptDialogResultMessage_Clone.cpp
// FUNCTION: 0x00709130
void *ScriptDialogResultMessage::Clone()
{
    return new ScriptDialogResultMessage(*this);
}

// From src/Messaging/0x007091B0_ScriptDialogResultMessage_InitType.cpp
// FUNCTION: 0x007091B0
void ScriptDialogResultMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007091D0_ScriptDialogResultMessage_Read.cpp
// FUNCTION: 0x007091D0
void ScriptDialogResultMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadInt32(&this->ScriptDialogResultMessage_data.dialogId);
    ((Messages::DataStream *)stream)->ReadInt32(&this->ScriptDialogResultMessage_data.resultCode);
    ((Messages::DataStream *)stream)->ReadInt32(&this->ScriptDialogResultMessage_data.targetObjectId);
}

// From src/Messaging/0x00709210_ScriptDialogResultMessage_GetName.cpp
// FUNCTION: 0x00709210
void *ScriptDialogResultMessage::GetName()
{
    static ECBase::ECString s_name(L"ScriptDialogResultMessage");
    return &s_name;
}
