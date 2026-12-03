#include "OnMinimapScaleChangedMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo OnMinimapScaleChangedMessage::s_classInfo = {-1, 0};
unsigned int OnMinimapScaleChangedMessage::GetType::s_guard;

// From src/Messaging/0x0067A570_OnMinimapScaleChangedMessage_GetType.cpp
// FUNCTION: 0x0067A570
void *OnMinimapScaleChangedMessage::GetType()
{
    if ((OnMinimapScaleChangedMessage::GetType::s_guard & 1) == 0)
    {
        OnMinimapScaleChangedMessage::GetType::s_guard = OnMinimapScaleChangedMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0067A5A0_OnMinimapScaleChangedMessage_InitType.cpp
// FUNCTION: 0x0067A5A0
void OnMinimapScaleChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0067A880_OnMinimapScaleChangedMessage_Create.cpp
// FUNCTION: 0x0067A880
void *OnMinimapScaleChangedMessage::Create()
{
    return new OnMinimapScaleChangedMessage();
}

// From src/Messaging/0x0067B920_OnMinimapScaleChangedMessage_Clone.cpp
// FUNCTION: 0x0067B920
void *OnMinimapScaleChangedMessage::Clone()
{
    OnMinimapScaleChangedMessage *p = new OnMinimapScaleChangedMessage(*this);
    return p;
}

// From src/Messaging/0x0067B990_OnMinimapScaleChangedMessage_GetName.cpp
// FUNCTION: 0x0067B990
void *OnMinimapScaleChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"OnMinimapScaleChangedMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00734520)
void OnMinimapScaleChangedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&scale);
}
