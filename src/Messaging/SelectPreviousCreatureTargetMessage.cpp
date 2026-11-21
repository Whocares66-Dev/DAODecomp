#include "../../include/SelectPreviousCreatureTargetMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772B20_SelectPreviousCreatureTargetMessage_GetType.cpp
// FUNCTION: 0x00772B20
void* SelectPreviousCreatureTargetMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772B60_SelectPreviousCreatureTargetMessage_InitType.cpp
// FUNCTION: 0x00772B60
void * SelectPreviousCreatureTargetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00777580_SelectPreviousCreatureTargetMessage_Create.cpp
// FUNCTION: 0x00777580
Messages::Message* SelectPreviousCreatureTargetMessage::Create()
{
    return new SelectPreviousCreatureTargetMessage();
}

// From src/Messaging/0x0077B920_SelectPreviousCreatureTargetMessage_Clone.cpp
// FUNCTION: 0x0077B920
void* SelectPreviousCreatureTargetMessage::Clone()
{
    return new SelectPreviousCreatureTargetMessage(*this);
}

// From src/Messaging/0x0077B990_SelectPreviousCreatureTargetMessage_GetName.cpp
// FUNCTION: 0x0077B990
void * SelectPreviousCreatureTargetMessage::GetName()
{
    static std::wstring s_name(L"SelectPreviousCreatureTargetMessage");
    return &s_name;
}
