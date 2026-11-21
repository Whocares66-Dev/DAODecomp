#include "../../include/SetCameraPresetMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007B1970_SetCameraPresetMessage_Create.cpp
// FUNCTION: 0x007B1970
void* SetCameraPresetMessage::Create()
{
    return new SetCameraPresetMessage();
}

// From src/Messaging/0x007B1F40_SetCameraPresetMessage_GetType.cpp
// FUNCTION: 0x007B1F40
void* SetCameraPresetMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007B1F70_SetCameraPresetMessage_Clone.cpp
// FUNCTION: 0x007B1F70
void* SetCameraPresetMessage::Clone()
{
    return new SetCameraPresetMessage(*this);
}

typedef struct SetCameraPresetMessage::GetType GetTypeGuard;
// From src/Messaging/0x007B1FE0_SetCameraPresetMessage_InitType.cpp
// FUNCTION: 0x007B1FE0
void* SetCameraPresetMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0) {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x007B2000_SetCameraPresetMessage_GetName.cpp
// FUNCTION: 0x007B2000
void* SetCameraPresetMessage::GetName()
{
    static std::wstring s_name(L"SetCameraPresetMessage");
    return &s_name;
}



