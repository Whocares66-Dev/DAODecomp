#include "DisplayFloatyMessage.h"
#include "Messages/DataStream.h"

Messages::ClassInfo DisplayFloatyMessage::s_classInfo = {-1, 0};
unsigned int DisplayFloatyMessage::GetType::s_guard;

// From
// src/Messaging/0x0064F5D0_DisplayFloatyMessage_DisplayFloatyMessage_FromArgs.cpp
// FUNCTION: 0x0064F5D0
DisplayFloatyMessage::DisplayFloatyMessage(int object, const ECBase::ECString &t, int style, int colour, float duration)
    : objectId(object), text(t)
{
    this->style = style;
    this->colour = colour;
    this->duration = duration;
}

// From src/Messaging/0x0064F650_DisplayFloatyMessage_GetType.cpp
// FUNCTION: 0x0064F650
void *DisplayFloatyMessage::GetType()
{
    if ((DisplayFloatyMessage::GetType::s_guard & 1) == 0)
    {
        DisplayFloatyMessage::GetType::s_guard = DisplayFloatyMessage::GetType::s_guard | 1;
        {
            if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
            {
                Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064F690_DisplayFloatyMessage_InitType.cpp
// FUNCTION: 0x0064F690
void DisplayFloatyMessage::InitType()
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

// From src/Messaging/0x0064F6F0_DisplayFloatyMessage_Read.cpp
// FUNCTION: 0x0064F6F0
void DisplayFloatyMessage::Read(void *stream)
{
    Messages::DataStream *s = static_cast<Messages::DataStream *>(stream);
    s->ReadUInt32(&this->objectId);
    s->ReadString(&this->text);
    s->ReadUInt32(&this->style);
    s->ReadUInt32(&this->colour);
    s->ReadFloat(&this->duration);
}

// From
// src/Messaging/0x0064F740_DisplayFloatyMessage_DisplayFloatyMessage_constDisplayFloatyMessage.cpp
// FUNCTION: 0x0064F740
DisplayFloatyMessage::DisplayFloatyMessage(const DisplayFloatyMessage &other)
    : Messages::GameMessage(other), objectId(other.objectId), text(other.text)
{
    style = other.style;
    colour = other.colour;
    duration = other.duration;
}

// From src/Messaging/0x00655D90_DisplayFloatyMessage_Clone.cpp
// FUNCTION: 0x00655D90
void *DisplayFloatyMessage::Clone()
{
    return new DisplayFloatyMessage(*this);
}

// From src/Messaging/0x00655E00_DisplayFloatyMessage_GetName.cpp
// FUNCTION: 0x00655E00
void *DisplayFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayFloatyMessage");
    return &s_name;
}

// From src/Messaging/0x00774FE0_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x00774FE0
DisplayFloatyMessage::DisplayFloatyMessage() : objectId(0)
{
    style = 0;
    colour = 0;
    duration = 0.0f;
}

// From src/Messaging/0x00778BF0_DisplayFloatyMessage_Create.cpp
// FUNCTION: 0x00778BF0
void *DisplayFloatyMessage::Create()
{
    return new DisplayFloatyMessage();
}

class __declspec(novtable) DisplayFloatyMessage;

// From src/Messaging/0x0064F970_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x0064F970
DisplayFloatyMessage::~DisplayFloatyMessage()
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayFloatyMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayFloatyMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayFloatyMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisplayFloatyMessage::vf20(int,int,int,int)
{}
