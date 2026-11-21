#include "../../include/SelectNextCharacterMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C33200;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00773D10_SelectNextCharacterMessage_GetType.cpp
// FUNCTION: 0x00773D10
void* SelectNextCharacterMessage::GetType()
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

// From src/Messaging/0x00773D50_SelectNextCharacterMessage_InitType.cpp
// FUNCTION: 0x00773D50
void * SelectNextCharacterMessage::InitType()
{
    if ((DAT_00C33200 & 1) == 0) {
        DAT_00C33200 = DAT_00C33200 | 1;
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

// From src/Messaging/0x007762D0_SelectNextCharacterMessage_Create.cpp
// FUNCTION: 0x007762D0
void * SelectNextCharacterMessage::Create()
{
    return new SelectNextCharacterMessage();
}

// From src/Messaging/0x0077D2A0_SelectNextCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D2A0
void * SelectNextCharacterMessage::Clone()
{
    return new SelectNextCharacterMessage(*this);
}

// From src/Messaging/0x0077D310_SelectNextCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D310
void * SelectNextCharacterMessage::GetName()
{
    static std::wstring s_name(L"SelectNextCharacterMessage");
    return &s_name;
}
