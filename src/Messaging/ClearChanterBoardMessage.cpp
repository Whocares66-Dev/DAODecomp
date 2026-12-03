#include "ClearChanterBoardMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ClearChanterBoardMessage::s_classInfo = {-1, 0};
unsigned int ClearChanterBoardMessage::GetType::s_guard;

// From src/Messaging/0x00774370_ClearChanterBoardMessage_GetType.cpp
// FUNCTION: 0x00774370
void *ClearChanterBoardMessage::GetType()
{
    if ((ClearChanterBoardMessage::GetType::s_guard & 1) == 0)
    {
        ClearChanterBoardMessage::GetType::s_guard = ClearChanterBoardMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007743B0_ClearChanterBoardMessage_InitType.cpp
// FUNCTION: 0x007743B0
void ClearChanterBoardMessage::InitType()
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

// From src/Messaging/0x00776850_ClearChanterBoardMessage_Create.cpp
// FUNCTION: 0x00776850
void *ClearChanterBoardMessage::Create()
{
    return new ClearChanterBoardMessage();
}

// From src/Messaging/0x0077DB60_ClearChanterBoardMessage_Clone.cpp
// FUNCTION: 0x0077DB60
void *ClearChanterBoardMessage::Clone()
{
    return new ClearChanterBoardMessage(*this);
}

// From src/Messaging/0x0077DBD0_ClearChanterBoardMessage_GetName.cpp
// FUNCTION: 0x0077DBD0
void *ClearChanterBoardMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearChanterBoardMessage");
    return (void *)&s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearChanterBoardMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearChanterBoardMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ClearChanterBoardMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ClearChanterBoardMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ClearChanterBoardMessage::vf20(int,int,int,int)
{}
