#include "../../include/ApplyPartyPickerChangesMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C341B4;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00774410_ApplyPartyPickerChangesMessage_GetType.cpp
// FUNCTION: 0x00774410
void* ApplyPartyPickerChangesMessage::GetType()
{
    if ((DAT_00C341B4 & 1) == 0) {
        DAT_00C341B4 = DAT_00C341B4 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774450_ApplyPartyPickerChangesMessage_InitType.cpp
// FUNCTION: 0x00774450
void * ApplyPartyPickerChangesMessage::InitType()
{
    if ((ApplyPartyPickerChangesMessage::GetType::s_guard & 1) == 0) {
        ApplyPartyPickerChangesMessage::GetType::s_guard = ApplyPartyPickerChangesMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007768B0_ApplyPartyPickerChangesMessage_Create.cpp
// FUNCTION: 0x007768B0
void * ApplyPartyPickerChangesMessage::Create()
{
    return new ApplyPartyPickerChangesMessage();
}

// From src/Messaging/0x0077DC40_ApplyPartyPickerChangesMessage_Clone.cpp
// FUNCTION: 0x0077DC40
void * ApplyPartyPickerChangesMessage::Clone()
{
    return new ApplyPartyPickerChangesMessage(*this);
}

// From src/Messaging/0x0077DCB0_ApplyPartyPickerChangesMessage_GetName.cpp
// FUNCTION: 0x0077DCB0
void * ApplyPartyPickerChangesMessage::GetName()
{
    static std::wstring s_name(L"ApplyPartyPickerChangesMessage");
    return &s_name;
}
