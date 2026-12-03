#include "FadeCompleteMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo FadeCompleteMessage::s_classInfo = {-1, 0};
unsigned int FadeCompleteMessage::GetType::s_guard;

// From src/Messaging/0x007282B0_FadeCompleteMessage_GetType.cpp
// FUNCTION: 0x007282B0
void *FadeCompleteMessage::GetType()
{
    if ((FadeCompleteMessage::GetType::s_guard & 1) == 0)
    {
        FadeCompleteMessage::GetType::s_guard = FadeCompleteMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007282F0_FadeCompleteMessage_InitType.cpp
// FUNCTION: 0x007282F0
void FadeCompleteMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00728350_FadeCompleteMessage_GetName.cpp
// FUNCTION: 0x00728350
void *FadeCompleteMessage::GetName()
{
    static ECBase::ECString s_name(L"FadeCompleteMessage");
    return &s_name;
}

// From src/Messaging/0x00728460_FadeCompleteMessage_Create.cpp
// FUNCTION: 0x00728460
void *FadeCompleteMessage::Create()
{
    return new FadeCompleteMessage();
}

// From src/Messaging/0x007284C0_FadeCompleteMessage_Clone.cpp
// FUNCTION: 0x007284C0
void *FadeCompleteMessage::Clone()
{
    return new FadeCompleteMessage(*this);
}
