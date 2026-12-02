#include "CharGenSelectLevelupClassMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSelectLevelupClassMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectLevelupClassMessage::GetType::s_guard;

// From src/Messaging/0x00733990_CharGenSelectLevelupClassMessage_GetType.cpp
// FUNCTION: 0x00733990
void *CharGenSelectLevelupClassMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007339D0_CharGenSelectLevelupClassMessage_InitType.cpp
// FUNCTION: 0x007339D0
void CharGenSelectLevelupClassMessage::InitType()
{
    if ((CharGenSelectLevelupClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectLevelupClassMessage::GetType::s_guard = CharGenSelectLevelupClassMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00733A30_CharGenSelectLevelupClassMessage_GetName.cpp
// FUNCTION: 0x00733A30
void *CharGenSelectLevelupClassMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectLevelupClassMessage");
    return (void *)&s_name;
}

// From src/Messaging/0x00733B00_CharGenSelectLevelupClassMessage_Create.cpp
// FUNCTION: 0x00733B00
void *CharGenSelectLevelupClassMessage::Create()
{
    CharGenSelectLevelupClassMessage *p = new CharGenSelectLevelupClassMessage();
    return p;
}

// From src/Messaging/0x00733B80_CharGenSelectLevelupClassMessage_Clone.cpp
// FUNCTION: 0x00733B80
void *CharGenSelectLevelupClassMessage::Clone()
{
    return new CharGenSelectLevelupClassMessage(*this);
}
