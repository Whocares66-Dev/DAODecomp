#include "PCH/GUIPCH.h"
#include "PlaySoundSetEntryMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PlaySoundSetEntryMessage::s_classInfo = {-1, 0};
unsigned int PlaySoundSetEntryMessage::GetType::s_guard;

// From src/Messaging/0x00606510_PlaySoundSetEntryMessage_GetType.cpp
// FUNCTION: 0x00606510
void *PlaySoundSetEntryMessage::GetType()
{
    if ((PlaySoundSetEntryMessage::GetType::s_guard & 1) == 0)
    {
        PlaySoundSetEntryMessage::GetType::s_guard = PlaySoundSetEntryMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606550_PlaySoundSetEntryMessage_InitType.cpp
// FUNCTION: 0x00606550
void PlaySoundSetEntryMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00607E20_PlaySoundSetEntryMessage_Create.cpp
// FUNCTION: 0x00607E20
void *PlaySoundSetEntryMessage::Create()
{
    return new PlaySoundSetEntryMessage();
}

// From src/Messaging/0x0060AD80_PlaySoundSetEntryMessage_Clone.cpp
// FUNCTION: 0x0060AD80
void *PlaySoundSetEntryMessage::Clone()
{
    PlaySoundSetEntryMessage *p = new PlaySoundSetEntryMessage(*this);
    return p;
}

// From src/Messaging/0x0060ADF0_PlaySoundSetEntryMessage_GetName.cpp
// FUNCTION: 0x0060ADF0
void *PlaySoundSetEntryMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"PlaySoundSetEntryMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PlaySoundSetEntryMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void PlaySoundSetEntryMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PlaySoundSetEntryMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PlaySoundSetEntryMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PlaySoundSetEntryMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void PlaySoundSetEntryMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&soundSetId);
}
