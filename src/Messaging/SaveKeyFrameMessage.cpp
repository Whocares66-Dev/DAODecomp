#include "../../include/SaveKeyFrameMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00773290_SaveKeyFrameMessage_GetType.cpp
// FUNCTION: 0x00773290
void* SaveKeyFrameMessage::GetType()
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

// From src/Messaging/0x007732D0_SaveKeyFrameMessage_InitType.cpp
// FUNCTION: 0x007732D0
void * SaveKeyFrameMessage::InitType()
{
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0) {
        SaveKeyFrameMessage::GetType::s_guard = SaveKeyFrameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (((int)s_classInfo.name == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0)) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00777DA0_SaveKeyFrameMessage_Create.cpp
// FUNCTION: 0x00777DA0
SaveKeyFrameMessage * SaveKeyFrameMessage::Create()
{
    return new SaveKeyFrameMessage();
}

// From src/Messaging/0x0077C1E0_SaveKeyFrameMessage_Clone.cpp
// FUNCTION: 0x0077C1E0
void* SaveKeyFrameMessage::Clone()
{
    return new SaveKeyFrameMessage(*this);
}

// From src/Messaging/0x0077C250_SaveKeyFrameMessage_GetName.cpp
// FUNCTION: 0x0077C250
void * SaveKeyFrameMessage::GetName()
{
    static std::wstring s_name(L"SaveKeyFrameMessage");
    return &s_name;
}
