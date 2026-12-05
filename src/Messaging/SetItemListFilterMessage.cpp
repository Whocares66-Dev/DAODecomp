#include "PCH/GUIPCH.h"
#include "SetItemListFilterMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetItemListFilterMessage::s_classInfo = {-1, 0};
unsigned int SetItemListFilterMessage::GetType::s_guard;

// From src/Messaging/0x00730C30_SetItemListFilterMessage_GetType.cpp
// FUNCTION: 0x00730C30
void *SetItemListFilterMessage::GetType()
{
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0)
    {
        SetItemListFilterMessage::GetType::s_guard = SetItemListFilterMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00730C60_SetItemListFilterMessage_Clone.cpp
// FUNCTION: 0x00730C60
void *SetItemListFilterMessage::Clone()
{
    return new SetItemListFilterMessage(*this);
}

// From src/Messaging/0x00730CD0_SetItemListFilterMessage_InitType.cpp
// FUNCTION: 0x00730CD0
void SetItemListFilterMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0)
    {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00730CF0_SetItemListFilterMessage_GetName.cpp
// FUNCTION: 0x00730CF0
void *SetItemListFilterMessage::GetName()
{
    static ECBase::ECString s_name(L"SetItemListFilterMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SetItemListFilterMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&filterKey);
}
