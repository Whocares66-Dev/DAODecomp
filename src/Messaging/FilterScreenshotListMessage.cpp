#include "PCH/GUIPCH.h"
#include "FilterScreenshotListMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo FilterScreenshotListMessage::s_classInfo = {-1, 0};
unsigned int FilterScreenshotListMessage::GetType::s_guard;

// From src/Messaging/0x00621B40_FilterScreenshotListMessage_GetType.cpp
// FUNCTION: 0x00621B40
void *FilterScreenshotListMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621B70_FilterScreenshotListMessage_Clone.cpp
// FUNCTION: 0x00621B70
void *FilterScreenshotListMessage::Clone()
{
    return new FilterScreenshotListMessage(*this);
}

// From src/Messaging/0x00621BE0_FilterScreenshotListMessage_InitType.cpp
// FUNCTION: 0x00621BE0
void FilterScreenshotListMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621C00_FilterScreenshotListMessage_GetName.cpp
// FUNCTION: 0x00621C00
void *FilterScreenshotListMessage::GetName()
{
    static ECBase::ECString s_name(L"FilterScreenshotListMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void FilterScreenshotListMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&filterType);
}
