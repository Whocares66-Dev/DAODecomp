#include "PCH/GUIPCH.h"
#include "SetBackpackSortMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetBackpackSortMessage::s_classInfo = {-1, 0};
unsigned int SetBackpackSortMessage::GetType::s_guard;

// From src/Messaging/0x00730D60_SetBackpackSortMessage_GetType.cpp
// FUNCTION: 0x00730D60
void *SetBackpackSortMessage::GetType()
{
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0)
    {
        SetBackpackSortMessage::GetType::s_guard = SetBackpackSortMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00730D90_SetBackpackSortMessage_Clone.cpp
// FUNCTION: 0x00730D90
void *SetBackpackSortMessage::Clone()
{
    return new SetBackpackSortMessage(*this);
}

// From src/Messaging/0x00730E00_SetBackpackSortMessage_InitType.cpp
// FUNCTION: 0x00730E00
void SetBackpackSortMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00730E20_SetBackpackSortMessage_GetName.cpp
// FUNCTION: 0x00730E20
void *SetBackpackSortMessage::GetName()
{
    static ECBase::ECString s_name(L"SetBackpackSortMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SetBackpackSortMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&sortMode);
}
