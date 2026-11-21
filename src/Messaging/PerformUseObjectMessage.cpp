#include "../../include/PerformUseObjectMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C360E0;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00773B30_PerformUseObjectMessage_GetType.cpp
// FUNCTION: 0x00773B30
void* PerformUseObjectMessage::GetType()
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

// From src/Messaging/0x00773B70_PerformUseObjectMessage_InitType.cpp
// FUNCTION: 0x00773B70
void* PerformUseObjectMessage::InitType()
{
    if ((DAT_00C360E0 & 1) == 0) {
        DAT_00C360E0 = DAT_00C360E0 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00778590_PerformUseObjectMessage_Create.cpp
// FUNCTION: 0x00778590
void* PerformUseObjectMessage::Create()
{
    return new PerformUseObjectMessage();
}

// From src/Messaging/0x0077CFF0_PerformUseObjectMessage_Clone.cpp
// FUNCTION: 0x0077CFF0
void * PerformUseObjectMessage::Clone()
{
    return new PerformUseObjectMessage(*this);
}

inline PerformUseObjectMessage::PerformUseObjectMessage(const PerformUseObjectMessage& other)
    : Messages::GameMessage(other)
{
    field4 = other.field4;
    field8 = other.field8;
    fieldC = other.fieldC;
}

// From src/Messaging/0x0077D070_PerformUseObjectMessage_GetName.cpp
// FUNCTION: 0x0077D070
void * PerformUseObjectMessage::GetName()
{
    static std::wstring s_name(L"PerformUseObjectMessage");
    return &s_name;
}

