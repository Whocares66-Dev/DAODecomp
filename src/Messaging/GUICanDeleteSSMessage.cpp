#include "PCH/GUIPCH.h"
#include "GUICanDeleteSSMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo GUICanDeleteSSMessage::s_classInfo = {-1, 0};
unsigned int GUICanDeleteSSMessage::GetType::s_guard;

// From src/Messaging/0x00621A10_GUICanDeleteSSMessage_GetType.cpp
// FUNCTION: 0x00621A10
void *GUICanDeleteSSMessage::GetType()
{
    if ((GUICanDeleteSSMessage::GetType::s_guard & 1) == 0)
    {
        GUICanDeleteSSMessage::GetType::s_guard = GUICanDeleteSSMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621A40_GUICanDeleteSSMessage_Clone.cpp
// FUNCTION: 0x00621A40
void *GUICanDeleteSSMessage::Clone()
{
    Messages::Message *result = 0;
    result = new GUICanDeleteSSMessage(*this);
    return result;
}

// From src/Messaging/0x00621AB0_GUICanDeleteSSMessage_InitType.cpp
// FUNCTION: 0x00621AB0
void GUICanDeleteSSMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621AD0_GUICanDeleteSSMessage_GetName.cpp
// FUNCTION: 0x00621AD0
void *GUICanDeleteSSMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICanDeleteSSMessage");
    return &s_name;
}

// the exe folds this body with 0x00774030
void GUICanDeleteSSMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}
