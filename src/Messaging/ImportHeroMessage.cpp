#include "PCH/GUIPCH.h"
#include "ImportHeroMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo ImportHeroMessage::s_classInfo = {-1, 0};
unsigned int ImportHeroMessage::GetType::s_guard;

// From src/Messaging/0x00773590_ImportHeroMessage_InitType.cpp
// FUNCTION: 0x00773590
void ImportHeroMessage::InitType()
{
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0)
    {
        ImportHeroMessage::GetType::s_guard = ImportHeroMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077C730_ImportHeroMessage_Clone.cpp
// FUNCTION: 0x0077C730
void *ImportHeroMessage::Clone()
{
    return new ImportHeroMessage(*this);
}

// From src/Messaging/0x0077C7A0_ImportHeroMessage_GetName.cpp
// FUNCTION: 0x0077C7A0
void *ImportHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"ImportHeroMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ImportHeroMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ImportHeroMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ImportHeroMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ImportHeroMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007735F0
void ImportHeroMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&heroIndex);
    input->ReadUInt32(&saveIndex);
}
