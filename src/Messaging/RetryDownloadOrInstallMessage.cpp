#include "RetryDownloadOrInstallMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RetryDownloadOrInstallMessage::s_classInfo = {-1, 0};
unsigned int RetryDownloadOrInstallMessage::GetType::s_guard;

// From src/Messaging/0x004B2750_RetryDownloadOrInstallMessage_GetType.cpp
// FUNCTION: 0x004B2750
void *RetryDownloadOrInstallMessage::GetType()
{
    static int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004B2780_RetryDownloadOrInstallMessage_InitType.cpp
// FUNCTION: 0x004B2780
void RetryDownloadOrInstallMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x004B30C0_RetryDownloadOrInstallMessage_Create.cpp
// FUNCTION: 0x004B30C0
void *RetryDownloadOrInstallMessage::Create()
{
    return new RetryDownloadOrInstallMessage();
}

// From src/Messaging/0x004B3870_RetryDownloadOrInstallMessage_Clone.cpp
// FUNCTION: 0x004B3870
void *RetryDownloadOrInstallMessage::Clone()
{
    return new RetryDownloadOrInstallMessage(*this);
}

// From src/Messaging/0x004B38E0_RetryDownloadOrInstallMessage_GetName.cpp
// FUNCTION: 0x004B38E0
void *RetryDownloadOrInstallMessage::GetName()
{
    static ECBase::ECString s_name(L"RetryDownloadOrInstallMessage");
    return &s_name;
}
