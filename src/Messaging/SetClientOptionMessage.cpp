#include "SetClientOptionMessage.h"

Messages::ClassInfo SetClientOptionMessage::s_classInfo = {-1, 0};
unsigned int SetClientOptionMessage::GetType::s_guard;

namespace
{
class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Serialize(void *p);
};
} // namespace

// From src/Messaging/0x005DD6D0_SetClientOptionMessage_GetType.cpp
// FUNCTION: 0x005DD6D0
void *SetClientOptionMessage::GetType()
{
    if ((SetClientOptionMessage::GetType::s_guard & 1) == 0)
    {
        SetClientOptionMessage::GetType::s_guard = SetClientOptionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x007756D0_SetClientOptionMessage_SetClientOptionMessage.cpp
// FUNCTION: 0x007756D0
SetClientOptionMessage::SetClientOptionMessage()
{
}

// From src/Messaging/0x00775740_SetClientOptionMessage_InitType.cpp
// FUNCTION: 0x00775740
void SetClientOptionMessage::InitType()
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

// From src/Messaging/0x007757A0_SetClientOptionMessage_Read.cpp
// FUNCTION: 0x007757A0
void SetClientOptionMessage::Read(void *stream)
{
    ((Archive *)stream)->Serialize(&this->name);
    ((Archive *)stream)->Serialize(&this->value);
}

// From
// src/Messaging/0x007757D0_SetClientOptionMessage_SetClientOptionMessage_constSetClientOptionMessage.cpp
// FUNCTION: 0x007757D0
SetClientOptionMessage::SetClientOptionMessage(const SetClientOptionMessage &other)
    : Messages::GameMessage(other), name(other.name), value(other.value)
{
}

// From
// src/Messaging/0x00775850_SetClientOptionMessage_SetClientOptionMessage.cpp
// The constructors store the vftable; the original destructor omits that store.
class __declspec(novtable) SetClientOptionMessage;

// FUNCTION: 0x00775850
SetClientOptionMessage::~SetClientOptionMessage()
{
}

// From src/Messaging/0x00779260_SetClientOptionMessage_Create.cpp
// FUNCTION: 0x00779260
void *SetClientOptionMessage::Create()
{
    return new SetClientOptionMessage();
}

// From src/Messaging/0x0077F680_SetClientOptionMessage_Clone.cpp
// FUNCTION: 0x0077F680
void *SetClientOptionMessage::Clone()
{
    return new SetClientOptionMessage(*this);
}

// From src/Messaging/0x0077F6F0_SetClientOptionMessage_GetName.cpp
// FUNCTION: 0x0077F6F0
void *SetClientOptionMessage::GetName()
{
    static ECBase::ECString s_name(L"SetClientOptionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetClientOptionMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetClientOptionMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetClientOptionMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetClientOptionMessage::vf20(int,int,int,int)
{}
