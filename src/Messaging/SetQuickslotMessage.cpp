#include "ECBase/ECString.h"
#include "SetQuickslotMessage.h"

Messages::ClassInfo SetQuickslotMessage::s_classInfo = {-1, 0};
unsigned int SetQuickslotMessage::GetType::s_guard;

class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void *p);
};

// From src/Messaging/0x0070AD90_SetQuickslotMessage_SetQuickslotMessage.cpp
// FUNCTION: 0x0070AD90
SetQuickslotMessage::SetQuickslotMessage() : creatureId(0), slotIndex(0), abilityId(0)
{
}

// From src/Messaging/0x0070AE00_SetQuickslotMessage_GetType.cpp
// FUNCTION: 0x0070AE00
void *SetQuickslotMessage::GetType()
{
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0)
    {
        SetQuickslotMessage::GetType::s_guard = SetQuickslotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070AE40_SetQuickslotMessage_InitType.cpp
// FUNCTION: 0x0070AE40
void SetQuickslotMessage::InitType()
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

// From src/Messaging/0x0070AEA0_SetQuickslotMessage_Read.cpp
// FUNCTION: 0x0070AEA0
void SetQuickslotMessage::Read(void *stream)
{
    Archive *s = (Archive *)stream;
    s->Slot8(&this->creatureId);
    s->Slot8(&this->slotIndex);
    s->Slot8(&this->abilityId);
    s->Slot5(&this->itemTag);
    s->Slot5(&this->itemTemplateResRef);
}

// From
// src/Messaging/0x0070AEF0_SetQuickslotMessage_SetQuickslotMessage_constSetQuickslotMessage.cpp
// FUNCTION: 0x0070AEF0
SetQuickslotMessage::SetQuickslotMessage(const SetQuickslotMessage &other)
    : Messages::GameMessage(other), creatureId(other.creatureId), slotIndex(other.slotIndex),
      abilityId(other.abilityId), itemTag(other.itemTag), itemTemplateResRef(other.itemTemplateResRef)
{
}

// Retain constructor vftable initialization, but omit the unused destructor
// store.
class __declspec(novtable) SetQuickslotMessage;

// From src/Messaging/0x0070AF80_SetQuickslotMessage_SetQuickslotMessage.cpp
// FUNCTION: 0x0070AF80
SetQuickslotMessage::~SetQuickslotMessage()
{
}

// From src/Messaging/0x0070B130_SetQuickslotMessage_Create.cpp
// FUNCTION: 0x0070B130
void *SetQuickslotMessage::Create()
{
    return new SetQuickslotMessage();
}

// From src/Messaging/0x0070C260_SetQuickslotMessage_Clone.cpp
// FUNCTION: 0x0070C260
void *SetQuickslotMessage::Clone()
{
    return new SetQuickslotMessage(*this);
}

// From src/Messaging/0x0070C2D0_SetQuickslotMessage_GetName.cpp
// FUNCTION: 0x0070C2D0
void *SetQuickslotMessage::GetName()
{
    static ECBase::ECString s_name(L"SetQuickslotMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetQuickslotMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetQuickslotMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetQuickslotMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetQuickslotMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetQuickslotMessage::vf20(int,int,int,int)
{}
