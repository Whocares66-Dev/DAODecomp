#include "SelectHeroMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectHeroMessage::s_classInfo = {-1, 0};
unsigned int SelectHeroMessage::GetType::s_guard;

// From src/Messaging/0x006CB4B0_SelectHeroMessage_GetType.cpp
// FUNCTION: 0x006CB4B0
void *SelectHeroMessage::GetType()
{
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0)
    {
        SelectHeroMessage::GetType::s_guard = SelectHeroMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00777EC0_SelectHeroMessage_Create.cpp
// FUNCTION: 0x00777EC0
void *SelectHeroMessage::Create(void)
{
    return new SelectHeroMessage();
}

// From src/Messaging/0x0077C480_SelectHeroMessage_Clone.cpp
// FUNCTION: 0x0077C480
void *SelectHeroMessage::Clone()
{
    return new SelectHeroMessage(*this);
}

// From src/Messaging/0x0077C4F0_SelectHeroMessage_GetName.cpp
// FUNCTION: 0x0077C4F0
void *SelectHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectHeroMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectHeroMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHeroMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHeroMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectHeroMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SelectHeroMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&heroIndex);
}
