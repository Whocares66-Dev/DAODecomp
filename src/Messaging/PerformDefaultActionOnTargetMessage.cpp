#include "../../include/PerformDefaultActionOnTargetMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007715E0_PerformDefaultActionOnTargetMessage_GetType.cpp
// FUNCTION: 0x007715E0
void* PerformDefaultActionOnTargetMessage::GetType()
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

// From src/Messaging/0x00771620_PerformDefaultActionOnTargetMessage_InitType.cpp
// FUNCTION: 0x00771620
void* PerformDefaultActionOnTargetMessage::InitType()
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

// From src/Messaging/0x00776B40_PerformDefaultActionOnTargetMessage_Create.cpp
// FUNCTION: 0x00776B40
void* PerformDefaultActionOnTargetMessage::Create()
{
    return new PerformDefaultActionOnTargetMessage();
}

// From src/Messaging/0x00779B50_PerformDefaultActionOnTargetMessage_Clone.cpp
// FUNCTION: 0x00779B50
void* PerformDefaultActionOnTargetMessage::Clone()
{
    return new PerformDefaultActionOnTargetMessage(*this);
}

// From src/Messaging/0x00779BC0_PerformDefaultActionOnTargetMessage_GetName.cpp
// FUNCTION: 0x00779BC0
void* PerformDefaultActionOnTargetMessage::GetName()
{
    static std::wstring s_name(L"PerformDefaultActionOnTargetMessage");
    return &s_name;
}
