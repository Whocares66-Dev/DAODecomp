#include "SelectPartyMemberIndexMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo SelectPartyMemberIndexMessage::s_classInfo = {-1, 0};
unsigned int SelectPartyMemberIndexMessage::GetType::s_guard;

// From src/Messaging/0x0070AA00_SelectPartyMemberIndexMessage_GetType.cpp
// FUNCTION: 0x0070AA00
void *SelectPartyMemberIndexMessage::GetType()
{
    if ((SelectPartyMemberIndexMessage::GetType::s_guard & 1) == 0)
    {
        SelectPartyMemberIndexMessage::GetType::s_guard = SelectPartyMemberIndexMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070AA40_SelectPartyMemberIndexMessage_InitType.cpp
// FUNCTION: 0x0070AA40
void SelectPartyMemberIndexMessage::InitType()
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

// From src/Messaging/0x0070AAA0_SelectPartyMemberIndexMessage_Read.cpp
// FUNCTION: 0x0070AAA0
void SelectPartyMemberIndexMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt16(&partyMemberIndex);
    input->ReadBool(&toggleSelection);
}

// From src/Messaging/0x0070BC90_SelectPartyMemberIndexMessage_Clone.cpp
// FUNCTION: 0x0070BC90
void *SelectPartyMemberIndexMessage::Clone()
{
    return new SelectPartyMemberIndexMessage(*this);
}

// From src/Messaging/0x0070BD00_SelectPartyMemberIndexMessage_GetName.cpp
// FUNCTION: 0x0070BD00
void *SelectPartyMemberIndexMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPartyMemberIndexMessage");
    return &s_name;
}

// From src/Messaging/0x00776390_SelectPartyMemberIndexMessage_Create.cpp
// FUNCTION: 0x00776390
void *SelectPartyMemberIndexMessage::Create()
{
    SelectPartyMemberIndexMessage *p = new SelectPartyMemberIndexMessage();
    if (p)
    {
        p->partyMemberIndex = 0;
        p->toggleSelection = false;
    }
    return p;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPartyMemberIndexMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPartyMemberIndexMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPartyMemberIndexMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPartyMemberIndexMessage::vf20(int,int,int,int)
{}
