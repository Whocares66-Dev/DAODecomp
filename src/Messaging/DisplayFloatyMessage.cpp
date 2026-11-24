#include "../../include/DisplayFloatyMessage.h"

class Stream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7(void* p);
    virtual void Slot8(void* p);
};

// From src/Messaging/0x0064F5D0_DisplayFloatyMessage_DisplayFloatyMessage_FromArgs.cpp
// FUNCTION: 0x0064F5D0
DisplayFloatyMessage::DisplayFloatyMessage(int object, const ECBase::ECString& t, int style, int colour, float duration)
    : unk4(object), text(t)
{
    unk24 = style;
    this->colour = colour;
    this->duration = duration;
}

// From src/Messaging/0x0064F650_DisplayFloatyMessage_GetType.cpp
// FUNCTION: 0x0064F650
void* DisplayFloatyMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        {
            static unsigned int s_guard;
            if ((s_guard & 1) == 0) {
                s_guard = s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064F690_DisplayFloatyMessage_InitType.cpp
// FUNCTION: 0x0064F690
void * DisplayFloatyMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((int)s_classInfo.name == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x0064F6F0_DisplayFloatyMessage_Read.cpp
// FUNCTION: 0x0064F6F0
void DisplayFloatyMessage::Read(void* stream)
{
    Stream* s = (Stream*)stream;
    s->Slot8(&this->unk4);
    s->Slot5(&this->text);
    s->Slot8(&this->unk24);
    s->Slot8(&this->colour);
    s->Slot7(&this->duration);
}

// From src/Messaging/0x0064F740_DisplayFloatyMessage_DisplayFloatyMessage_constDisplayFloatyMessage.cpp
// FUNCTION: 0x0064F740
DisplayFloatyMessage::DisplayFloatyMessage(const DisplayFloatyMessage& other)
    : Messages::GameMessage(other), unk4(other.unk4), text(other.text)
{
    unk24 = other.unk24;
    colour = other.colour;
    duration = other.duration;
}

// From src/Messaging/0x00655D90_DisplayFloatyMessage_Clone.cpp
// FUNCTION: 0x00655D90
void* DisplayFloatyMessage::Clone()
{
    return new DisplayFloatyMessage(*this);
}

// From src/Messaging/0x00655E00_DisplayFloatyMessage_GetName.cpp
// FUNCTION: 0x00655E00
void* DisplayFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayFloatyMessage");
    return &s_name;
}

// From src/Messaging/0x00774FE0_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x00774FE0
DisplayFloatyMessage::DisplayFloatyMessage() : unk4(0)
{
    unk24 = 0;
    colour = 0;
    duration = 0.0f;
}

// From src/Messaging/0x00778BF0_DisplayFloatyMessage_Create.cpp
// FUNCTION: 0x00778BF0
void* DisplayFloatyMessage::Create()
{
    return new DisplayFloatyMessage();
}


class __declspec(novtable) DisplayFloatyMessage;

// From src/Messaging/0x0064F970_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x0064F970
DisplayFloatyMessage::~DisplayFloatyMessage()
{
}

