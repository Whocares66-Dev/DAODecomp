// The original translation unit of the object 0x007734F0..0x00773590 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "UpdateHeroAppearanceMessage.h"
#include "ECBase/ECString.h"

#include "Messages/DataStream.h"

// From src/Messaging/0x007734F0_UpdateHeroAppearanceMessage_InitType.cpp
// FUNCTION: 0x007734F0
void UpdateHeroAppearanceMessage::InitType()
{
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0)
    {
        UpdateHeroAppearanceMessage::GetType::s_guard = UpdateHeroAppearanceMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00773550_UpdateHeroAppearanceMessage_Read.cpp
// FUNCTION: 0x00773550
void UpdateHeroAppearanceMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadInt32(&this->heroIndex);
    ((Messages::DataStream *)stream)->ReadUInt32(&this->saveIndex);
    ((Messages::DataStream *)stream)->ReadUInt32(&this->refreshSaveList);
}
