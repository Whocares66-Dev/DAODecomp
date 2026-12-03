#include "CenterOnMainPartyMemberMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CenterOnMainPartyMemberMessage::s_classInfo = {-1, 0};
unsigned int CenterOnMainPartyMemberMessage::GetType::s_guard;

// From src/Messaging/0x00774190_CenterOnMainPartyMemberMessage_GetType.cpp
// FUNCTION: 0x00774190
void *CenterOnMainPartyMemberMessage::GetType()
{
    if ((CenterOnMainPartyMemberMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnMainPartyMemberMessage::GetType::s_guard = CenterOnMainPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007741D0_CenterOnMainPartyMemberMessage_InitType.cpp
// FUNCTION: 0x007741D0
void CenterOnMainPartyMemberMessage::InitType()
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

// From src/Messaging/0x00776610_CenterOnMainPartyMemberMessage_Create.cpp
// FUNCTION: 0x00776610
Messages::Message *CenterOnMainPartyMemberMessage::Create()
{
    return new CenterOnMainPartyMemberMessage();
}

// From src/Messaging/0x0077D8C0_CenterOnMainPartyMemberMessage_Clone.cpp
// FUNCTION: 0x0077D8C0
void *CenterOnMainPartyMemberMessage::Clone()
{
    return new CenterOnMainPartyMemberMessage(*this);
}

// From src/Messaging/0x0077D930_CenterOnMainPartyMemberMessage_GetName.cpp
// FUNCTION: 0x0077D930
void *CenterOnMainPartyMemberMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnMainPartyMemberMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CenterOnMainPartyMemberMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnMainPartyMemberMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnMainPartyMemberMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CenterOnMainPartyMemberMessage::vf20(int,int,int,int)
{}
