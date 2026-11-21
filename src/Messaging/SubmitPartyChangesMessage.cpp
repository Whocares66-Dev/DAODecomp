#include "../../include/SubmitPartyChangesMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007654B0_SubmitPartyChangesMessage_GetType.cpp
// FUNCTION: 0x007654B0
void* SubmitPartyChangesMessage::GetType()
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

// From src/Messaging/0x00775E90_SubmitPartyChangesMessage_InitType.cpp
// FUNCTION: 0x00775E90
void * SubmitPartyChangesMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1) {
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00779770_SubmitPartyChangesMessage_Create.cpp
// FUNCTION: 0x00779770
Messages::Message * SubmitPartyChangesMessage::Create()
{
    return new SubmitPartyChangesMessage();
}

// From src/Messaging/0x0077FE80_SubmitPartyChangesMessage_Clone.cpp
// FUNCTION: 0x0077FE80
void * SubmitPartyChangesMessage::Clone()
{
    return new SubmitPartyChangesMessage(*this);
}

// From src/Messaging/0x0077FEF0_SubmitPartyChangesMessage_GetName.cpp
// FUNCTION: 0x0077FEF0
void * SubmitPartyChangesMessage::GetName()
{
    static std::wstring s_name(L"SubmitPartyChangesMessage");
    return &s_name;
}
