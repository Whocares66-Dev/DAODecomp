#include "PCH/GUIPCH.h"
#include "LoadScreenshotInfoMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo LoadScreenshotInfoMessage::s_classInfo = {-1, 0};
unsigned int LoadScreenshotInfoMessage::GetType::s_guard;

// From src/Messaging/0x00621C70_LoadScreenshotInfoMessage_GetType.cpp
// FUNCTION: 0x00621C70
void *LoadScreenshotInfoMessage::GetType()
{
    if ((LoadScreenshotInfoMessage::GetType::s_guard & 1) == 0)
    {
        LoadScreenshotInfoMessage::GetType::s_guard = LoadScreenshotInfoMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621CA0_LoadScreenshotInfoMessage_Clone.cpp
// FUNCTION: 0x00621CA0
void *LoadScreenshotInfoMessage::Clone()
{
    return new LoadScreenshotInfoMessage(*this);
}

// From src/Messaging/0x00621D10_LoadScreenshotInfoMessage_InitType.cpp
// FUNCTION: 0x00621D10
void LoadScreenshotInfoMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621D30_LoadScreenshotInfoMessage_GetName.cpp
// FUNCTION: 0x00621D30
void *LoadScreenshotInfoMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadScreenshotInfoMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void LoadScreenshotInfoMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&screenshotIndex);
}
