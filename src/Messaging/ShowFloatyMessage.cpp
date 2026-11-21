#include "../../include/ShowFloatyMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C37A9C;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00775050_ShowFloatyMessage_GetType.cpp
// FUNCTION: 0x00775050
void* ShowFloatyMessage::GetType()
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

// From src/Messaging/0x00775090_ShowFloatyMessage_InitType.cpp
// FUNCTION: 0x00775090
void* ShowFloatyMessage::InitType()
{
    if ((DAT_00C37A9C & 1) == 0) {
        DAT_00C37A9C = DAT_00C37A9C | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((int)s_classInfo.name == -1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00778C60_ShowFloatyMessage_Create.cpp
// FUNCTION: 0x00778C60
Messages::GameMessage* ShowFloatyMessage::Create()
{
    return new ShowFloatyMessage();
}

// From src/Messaging/0x0077EC00_ShowFloatyMessage_Clone.cpp
// FUNCTION: 0x0077EC00
void* ShowFloatyMessage::Clone()
{
    ShowFloatyMessage* p = new ShowFloatyMessage(*this);
    return p;
}

// From src/Messaging/0x0077EC70_ShowFloatyMessage_GetName.cpp
// FUNCTION: 0x0077EC70
void* ShowFloatyMessage::GetName()
{
    static std::wstring s_name(L"ShowFloatyMessage");
    return &s_name;
}

