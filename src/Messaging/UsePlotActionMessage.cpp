#include "UsePlotActionMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UsePlotActionMessage::s_classInfo = {-1, 0};
unsigned int UsePlotActionMessage::GetType::s_guard;

// From src/Messaging/0x00773620_UsePlotActionMessage_GetType.cpp
// FUNCTION: 0x00773620
void *UsePlotActionMessage::GetType()
{
    if ((UsePlotActionMessage::GetType::s_guard & 1) == 0)
    {
        UsePlotActionMessage::GetType::s_guard = UsePlotActionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773660_UsePlotActionMessage_InitType.cpp
// FUNCTION: 0x00773660
void UsePlotActionMessage::InitType()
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

// From src/Messaging/0x00778130_UsePlotActionMessage_Create.cpp
// FUNCTION: 0x00778130
void *UsePlotActionMessage::Create()
{
    return new UsePlotActionMessage();
}

// From src/Messaging/0x0077C810_UsePlotActionMessage_Clone.cpp
// FUNCTION: 0x0077C810
void *UsePlotActionMessage::Clone()
{
    return new UsePlotActionMessage(*this);
}

// From src/Messaging/0x0077C880_UsePlotActionMessage_GetName.cpp
// FUNCTION: 0x0077C880
void *UsePlotActionMessage::GetName()
{
    static ECBase::ECString s_name(L"UsePlotActionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UsePlotActionMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UsePlotActionMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UsePlotActionMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UsePlotActionMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void UsePlotActionMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&plotActionIndex);
}
