#include "PCH/GUIPCH.h"
#include "SelectScreenshotMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectScreenshotMessage::s_classInfo = {-1, 0};
unsigned int SelectScreenshotMessage::GetType::s_guard;

#include "Messages/DataStream.h"

// From src/Messaging/0x006213F0_SelectScreenshotMessage_GetType.cpp
// FUNCTION: 0x006213F0
void *SelectScreenshotMessage::GetType()
{
    if ((SelectScreenshotMessage::GetType::s_guard & 1) == 0)
    {
        SelectScreenshotMessage::GetType::s_guard = SelectScreenshotMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621420_SelectScreenshotMessage_Clone.cpp
// FUNCTION: 0x00621420
void *SelectScreenshotMessage::Clone()
{
    return new SelectScreenshotMessage(*this);
}

// From src/Messaging/0x00621490_SelectScreenshotMessage_InitType.cpp
// FUNCTION: 0x00621490
void SelectScreenshotMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006214B0_SelectScreenshotMessage_Read.cpp
// FUNCTION: 0x006214B0
void SelectScreenshotMessage::Read(void *stream)
{
    Messages::DataStream *s = (Messages::DataStream *)stream;
    s->ReadInt32(&this->screenshotIndex);
    s->ReadBool(&this->isSelected);
}

// From src/Messaging/0x006214E0_SelectScreenshotMessage_GetName.cpp
// FUNCTION: 0x006214E0
void *SelectScreenshotMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectScreenshotMessage");
    return &s_name;
}
