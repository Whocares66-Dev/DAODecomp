#include "../../include/PushGUIScreenMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

__forceinline void* Messages::GameMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0051B200_PushGUIScreenMessage_PushGUIScreenMessage_FromName.cpp
// FUNCTION: 0x0051B200
PushGUIScreenMessage::PushGUIScreenMessage(const std::wstring& text) : name(text)
{
}

// From src/Messaging/0x0051B260_PushGUIScreenMessage_GetType.cpp
// FUNCTION: 0x0051B260
void* PushGUIScreenMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        GameMessage::GetType();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0051B2A0_PushGUIScreenMessage_InitType.cpp
// FUNCTION: 0x0051B2A0
void* PushGUIScreenMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        GameMessage::GetType();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1) {
        GameMessage::GetType();
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x0051B300_PushGUIScreenMessage_PushGUIScreenMessage_constPushGUIScreenMessage.cpp
// FUNCTION: 0x0051B300
PushGUIScreenMessage::PushGUIScreenMessage(const PushGUIScreenMessage& other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x0051CB10_PushGUIScreenMessage_Clone.cpp
// FUNCTION: 0x0051CB10
void * PushGUIScreenMessage::Clone()
{
    return new PushGUIScreenMessage(*this);
}

// From src/Messaging/0x0051CB80_PushGUIScreenMessage_GetName.cpp
// FUNCTION: 0x0051CB80
void * PushGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"PushGUIScreenMessage");
    return &s_name;
}

// From src/Messaging/0x00772EF0_PushGUIScreenMessage_PushGUIScreenMessage.cpp
// FUNCTION: 0x00772EF0
PushGUIScreenMessage::PushGUIScreenMessage()
{
}

// From src/Messaging/0x007778D0_PushGUIScreenMessage_Create.cpp
// FUNCTION: 0x007778D0
void * PushGUIScreenMessage::Create()
{
    return new PushGUIScreenMessage();
}

