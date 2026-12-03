#include "CenterOnObjectMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CenterOnObjectMessage::s_classInfo = {-1, 0};
unsigned int CenterOnObjectMessage::GetType::s_guard;

// From src/Messaging/0x00774230_CenterOnObjectMessage_GetType.cpp
// FUNCTION: 0x00774230
void *CenterOnObjectMessage::GetType()
{
    if ((CenterOnObjectMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnObjectMessage::GetType::s_guard = CenterOnObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774270_CenterOnObjectMessage_InitType.cpp
// FUNCTION: 0x00774270
void CenterOnObjectMessage::InitType()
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

// From src/Messaging/0x007766D0_CenterOnObjectMessage_Create.cpp
// FUNCTION: 0x007766D0
void *CenterOnObjectMessage::Create()
{
    return new CenterOnObjectMessage();
}

// From src/Messaging/0x0077D9A0_CenterOnObjectMessage_Clone.cpp
// FUNCTION: 0x0077D9A0
void *CenterOnObjectMessage::Clone()
{
    return new CenterOnObjectMessage(*this);
}

// From src/Messaging/0x0077DA10_CenterOnObjectMessage_GetName.cpp
// FUNCTION: 0x0077DA10
void *CenterOnObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnObjectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CenterOnObjectMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CenterOnObjectMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnObjectMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnObjectMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CenterOnObjectMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void CenterOnObjectMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&objectId);
}
