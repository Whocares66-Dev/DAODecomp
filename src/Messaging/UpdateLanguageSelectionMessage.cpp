#include "UpdateLanguageSelectionMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UpdateLanguageSelectionMessage::s_classInfo = {-1, 0};
unsigned int UpdateLanguageSelectionMessage::GetType::s_guard;

// From src/Messaging/0x006197C0_UpdateLanguageSelectionMessage_Create.cpp
// FUNCTION: 0x006197C0
void *UpdateLanguageSelectionMessage::Create()
{
    return new UpdateLanguageSelectionMessage();
}

// From src/Messaging/0x0061A730_UpdateLanguageSelectionMessage_GetType.cpp
// FUNCTION: 0x0061A730
void *UpdateLanguageSelectionMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A760_UpdateLanguageSelectionMessage_Clone.cpp
// FUNCTION: 0x0061A760
void *UpdateLanguageSelectionMessage::Clone()
{
    return new UpdateLanguageSelectionMessage(*this);
}

// From src/Messaging/0x0061A7D0_UpdateLanguageSelectionMessage_InitType.cpp
// FUNCTION: 0x0061A7D0
void UpdateLanguageSelectionMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A7F0_UpdateLanguageSelectionMessage_GetName.cpp
// FUNCTION: 0x0061A7F0
void *UpdateLanguageSelectionMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateLanguageSelectionMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void UpdateLanguageSelectionMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&languageIndex);
}
