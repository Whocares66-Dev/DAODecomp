#include "DirtyPresetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DirtyPresetMessage::s_classInfo = {-1, 0};
unsigned int DirtyPresetMessage::GetType::s_guard;

// From src/Messaging/0x007AC020_DirtyPresetMessage_GetType.cpp
// FUNCTION: 0x007AC020
void *DirtyPresetMessage::GetType()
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

// From src/Messaging/0x007AC060_DirtyPresetMessage_InitType.cpp
// FUNCTION: 0x007AC060
void DirtyPresetMessage::InitType()
{
    if ((DirtyPresetMessage::GetType::s_guard & 1) == 0)
    {
        DirtyPresetMessage::GetType::s_guard = DirtyPresetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007AC480_DirtyPresetMessage_Create.cpp
// FUNCTION: 0x007AC480
void *DirtyPresetMessage::Create()
{
    DirtyPresetMessage *p = new DirtyPresetMessage();
    return p;
}

// From src/Messaging/0x007AC760_DirtyPresetMessage_Clone.cpp
// FUNCTION: 0x007AC760
void *DirtyPresetMessage::Clone()
{
    DirtyPresetMessage *p = new DirtyPresetMessage(*this);
    return p;
}

// From src/Messaging/0x007AC7D0_DirtyPresetMessage_GetName.cpp
// FUNCTION: 0x007AC7D0
void *DirtyPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"DirtyPresetMessage");
    return &s_name;
}
