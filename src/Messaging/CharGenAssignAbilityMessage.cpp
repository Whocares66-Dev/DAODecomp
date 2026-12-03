#include "CharGenAssignAbilityMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenAssignAbilityMessage::s_classInfo = {-1, 0};
unsigned int CharGenAssignAbilityMessage::GetType::s_guard;

class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void *p);
    virtual void Slot9(void *p);
};

// From src/Messaging/0x007FC2E0_CharGenAssignAbilityMessage_GetType.cpp
// FUNCTION: 0x007FC2E0
void *CharGenAssignAbilityMessage::GetType()
{
    if ((CharGenAssignAbilityMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAbilityMessage::GetType::s_guard = CharGenAssignAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC320_CharGenAssignAbilityMessage_InitType.cpp
// FUNCTION: 0x007FC320
void CharGenAssignAbilityMessage::InitType()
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

// From src/Messaging/0x007FC380_CharGenAssignAbilityMessage_Read.cpp
// FUNCTION: 0x007FC380
void CharGenAssignAbilityMessage::Read(void *stream)
{
    ((Archive *)stream)->Slot8(&this->creatureId);
    ((Archive *)stream)->Slot9(&this->abilityId);
    ((Archive *)stream)->Slot9(&this->unkC);
}

// From src/Messaging/0x007FC3C0_CharGenAssignAbilityMessage_GetName.cpp
// FUNCTION: 0x007FC3C0
void *CharGenAssignAbilityMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenAssignAbilityMessage");
    return &s_name;
}

// From src/Messaging/0x007FC9A0_CharGenAssignAbilityMessage_Clone.cpp
// FUNCTION: 0x007FC9A0
void *CharGenAssignAbilityMessage::Clone()
{
    return new CharGenAssignAbilityMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenAssignAbilityMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAbilityMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAbilityMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenAssignAbilityMessage::vf20(int,int,int,int)
{}
