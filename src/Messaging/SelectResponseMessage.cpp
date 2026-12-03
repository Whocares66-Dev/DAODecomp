#include "SelectResponseMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectResponseMessage::s_classInfo = {-1, 0};
unsigned int SelectResponseMessage::GetType::s_guard;

// From src/Messaging/0x007724E0_SelectResponseMessage_GetType.cpp
// FUNCTION: 0x007724E0
void *SelectResponseMessage::GetType()
{
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0)
    {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772520_SelectResponseMessage_InitType.cpp
// FUNCTION: 0x00772520
void SelectResponseMessage::InitType()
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

// From src/Messaging/0x007761D0_SelectResponseMessage_Create.cpp
// FUNCTION: 0x007761D0
void *SelectResponseMessage::Create()
{
    SelectResponseMessage *p = new SelectResponseMessage();
    return p;
}

// From src/Messaging/0x0077B050_SelectResponseMessage_Clone.cpp
// FUNCTION: 0x0077B050
void *SelectResponseMessage::Clone()
{
    SelectResponseMessage *p = new SelectResponseMessage(*this);
    return p;
}

// From src/Messaging/0x0077B0C0_SelectResponseMessage_GetName.cpp
// FUNCTION: 0x0077B0C0
void *SelectResponseMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectResponseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectResponseMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SelectResponseMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectResponseMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectResponseMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectResponseMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SelectResponseMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&responseIndex);
}
