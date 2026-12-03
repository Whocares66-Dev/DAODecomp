#include "InstallContentMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo InstallContentMessage::s_classInfo = {-1, 0};
unsigned int InstallContentMessage::GetType::s_guard;

// From src/Messaging/0x004B26B0_InstallContentMessage_GetType.cpp
// FUNCTION: 0x004B26B0
void *InstallContentMessage::GetType()
{
    if ((InstallContentMessage::GetType::s_guard & 1) == 0)
    {
        InstallContentMessage::GetType::s_guard = InstallContentMessage::GetType::s_guard | 1;
        InstallContentMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &InstallContentMessage::s_classInfo;
}

// From src/Messaging/0x004B26E0_InstallContentMessage_InitType.cpp
// FUNCTION: 0x004B26E0
void InstallContentMessage::InitType()
{
    if ((InstallContentMessage::GetType::s_guard & 1) == 0)
    {
        InstallContentMessage::GetType::s_guard = InstallContentMessage::GetType::s_guard | 1;
        InstallContentMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x004B36B0_InstallContentMessage_Clone.cpp
// FUNCTION: 0x004B36B0
void *InstallContentMessage::Clone()
{
    return new InstallContentMessage(*this);
}

// From src/Messaging/0x004B3720_InstallContentMessage_GetName.cpp
// FUNCTION: 0x004B3720
void *InstallContentMessage::GetName()
{
    static ECBase::ECString s_name(L"InstallContentMessage");
    return (void *)&s_name;
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x00774030
void InstallContentMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}
