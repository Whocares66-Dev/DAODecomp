#include "../../include/ShowBookFrontMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00716AB0_ShowBookFrontMessage_Create.cpp
// FUNCTION: 0x00716AB0
void * ShowBookFrontMessage::Create()
{
    return new ShowBookFrontMessage();
}

// From src/Messaging/0x00716D00_ShowBookFrontMessage_GetType.cpp
// FUNCTION: 0x00716D00
void * ShowBookFrontMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716D30_ShowBookFrontMessage_Clone.cpp
// FUNCTION: 0x00716D30
void * ShowBookFrontMessage::Clone()
{
    return new ShowBookFrontMessage(*this);
}

// From src/Messaging/0x00716DA0_ShowBookFrontMessage_InitType.cpp
// FUNCTION: 0x00716DA0
void * ShowBookFrontMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}

// From src/Messaging/0x00716DC0_ShowBookFrontMessage_GetName.cpp
// FUNCTION: 0x00716DC0
void * ShowBookFrontMessage::GetName()
{
    static std::wstring s_name(L"ShowBookFrontMessage");
    return &s_name;
}
