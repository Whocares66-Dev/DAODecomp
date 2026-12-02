#include "CloseStoreMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CloseStoreMessage::s_classInfo = {-1, 0};
unsigned int CloseStoreMessage::GetType::s_guard;

// From src/Messaging/0x00729290_CloseStoreMessage_GetType.cpp
// FUNCTION: 0x00729290
void *CloseStoreMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007292C0_CloseStoreMessage_Clone.cpp
// FUNCTION: 0x007292C0
void *CloseStoreMessage::Clone()
{
    return new CloseStoreMessage(*this);
}

// From src/Messaging/0x00729330_CloseStoreMessage_InitType.cpp
// FUNCTION: 0x00729330
void CloseStoreMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00729350_CloseStoreMessage_GetName.cpp
// FUNCTION: 0x00729350
void *CloseStoreMessage::GetName()
{
    static ECBase::ECString s_name(L"CloseStoreMessage");
    return &s_name;
}

// From src/Messaging/0x007EB060_CloseStoreMessage_Create.cpp
// FUNCTION: 0x007EB060
void *CloseStoreMessage::Create()
{
    return new CloseStoreMessage();
}
