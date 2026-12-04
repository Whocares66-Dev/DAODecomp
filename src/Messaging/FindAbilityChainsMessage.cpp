#include "FindAbilityChainsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo FindAbilityChainsMessage::s_classInfo = {-1, 0};
unsigned int FindAbilityChainsMessage::GetType::s_guard;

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

// From src/Messaging/0x00717C00_FindAbilityChainsMessage_GetType.cpp
// FUNCTION: 0x00717C00
void *FindAbilityChainsMessage::GetType()
{
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0)
    {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00717C40_FindAbilityChainsMessage_InitType.cpp
// FUNCTION: 0x00717C40
void FindAbilityChainsMessage::InitType()
{
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0)
    {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00717CA0_FindAbilityChainsMessage_Read.cpp
// FUNCTION: 0x00717CA0
void FindAbilityChainsMessage::Read(void *stream)
{
    Archive *ar = (Archive *)stream;
    ar->Slot8(&this->creatureId);
    ar->Slot9(&this->abilityKind);
    ar->Slot8(&this->showInCharGenMask);
}

// From src/Messaging/0x00717CE0_FindAbilityChainsMessage_Create.cpp
// FUNCTION: 0x00717CE0
void *FindAbilityChainsMessage::Create()
{
    return new FindAbilityChainsMessage();
}

// From src/Messaging/0x00718400_FindAbilityChainsMessage_Clone.cpp
// FUNCTION: 0x00718400
void *FindAbilityChainsMessage::Clone()
{
    return new FindAbilityChainsMessage(*this);
}

// From src/Messaging/0x00718480_FindAbilityChainsMessage_GetName.cpp
// FUNCTION: 0x00718480
void *FindAbilityChainsMessage::GetName()
{
    static ECBase::ECString s_name(L"FindAbilityChainsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void FindAbilityChainsMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void FindAbilityChainsMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FindAbilityChainsMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FindAbilityChainsMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void FindAbilityChainsMessage::vf20(int, int, int, int)
{
}
