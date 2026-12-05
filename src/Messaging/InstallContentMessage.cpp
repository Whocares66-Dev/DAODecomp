#include "PCH/GUIPCH.h"
#include "InstallContentMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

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

// the exe folds this body with 0x00774030
void InstallContentMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}
