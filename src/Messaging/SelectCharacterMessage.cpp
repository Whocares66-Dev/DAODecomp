#include "SelectCharacterMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectCharacterMessage::s_classInfo = {-1, 0};
unsigned int SelectCharacterMessage::GetType::s_guard;

// From src/Messaging/0x00773C70_SelectCharacterMessage_GetType.cpp
// FUNCTION: 0x00773C70
void *SelectCharacterMessage::GetType()
{
    if ((SelectCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectCharacterMessage::GetType::s_guard = SelectCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773CB0_SelectCharacterMessage_InitType.cpp
// FUNCTION: 0x00773CB0
void SelectCharacterMessage::InitType()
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
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00776250_SelectCharacterMessage_Create.cpp
// FUNCTION: 0x00776250
void *SelectCharacterMessage::Create(void)
{
    return new SelectCharacterMessage();
}

// From src/Messaging/0x0077D1C0_SelectCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D1C0
void *SelectCharacterMessage::Clone()
{
    return new SelectCharacterMessage(*this);
}

// From src/Messaging/0x0077D230_SelectCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D230
void *SelectCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectCharacterMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectCharacterMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SelectCharacterMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectCharacterMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectCharacterMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectCharacterMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SelectCharacterMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&characterId);
}
