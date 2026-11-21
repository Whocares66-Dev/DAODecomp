#include "../../include/TestMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0072A2C0_TestMessage_Create.cpp
// FUNCTION: 0x0072A2C0
void* TestMessage::Create()
{
    TestMessage* p = new TestMessage();
    return p;
}

// From src/Messaging/0x0072A340_TestMessage_GetType.cpp
// FUNCTION: 0x0072A340
void* TestMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0072A370_TestMessage_Clone.cpp
// FUNCTION: 0x0072A370
void* TestMessage::Clone()
{
    TestMessage* p = new TestMessage(*this);
    return p;
}

// From src/Messaging/0x0072A3E0_TestMessage_InitType.cpp
// FUNCTION: 0x0072A3E0
void* TestMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x0072A400_TestMessage_GetName.cpp
// FUNCTION: 0x0072A400
void* TestMessage::GetName()
{
    static std::wstring s_name(L"TestMessage");
    return &s_name;
}
