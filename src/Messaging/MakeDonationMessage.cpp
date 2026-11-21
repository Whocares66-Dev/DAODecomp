#include "../../include/MakeDonationMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C37A98;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007744B0_MakeDonationMessage_GetType.cpp
// FUNCTION: 0x007744B0
void* MakeDonationMessage::GetType()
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

// From src/Messaging/0x007744F0_MakeDonationMessage_InitType.cpp
// FUNCTION: 0x007744F0
void * MakeDonationMessage::InitType()
{
    if ((DAT_00C37A98 & 1) == 0) {
        DAT_00C37A98 = DAT_00C37A98 | 1;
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

// From src/Messaging/0x007769F0_MakeDonationMessage_Create.cpp
// FUNCTION: 0x007769F0
void * MakeDonationMessage::Create()
{
    return new MakeDonationMessage();
}

// From src/Messaging/0x0077DD20_MakeDonationMessage_Clone.cpp
// FUNCTION: 0x0077DD20
void * MakeDonationMessage::Clone()
{
    return new MakeDonationMessage(*this);
}

// From src/Messaging/0x0077DD90_MakeDonationMessage_GetName.cpp
// FUNCTION: 0x0077DD90
void * MakeDonationMessage::GetName()
{
    static std::wstring s_name(L"MakeDonationMessage");
    return &s_name;
}
