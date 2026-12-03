#include "ShowItemExamineMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowItemExamineMessage::s_classInfo = {-1, 0};
unsigned int ShowItemExamineMessage::GetType::s_guard;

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
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void *p);
};

void FUN_00AD76C0();

int __cdecl atexit(void(__cdecl *func)(void));

// From
// src/Messaging/0x0071FD60_ShowItemExamineMessage_ShowItemExamineMessage.cpp
// FUNCTION: 0x0071FD60
ShowItemExamineMessage::ShowItemExamineMessage()
{
    flag20 = false;
    flag21 = false;
}

// From
// src/Messaging/0x0071FDC0_ShowItemExamineMessage_ShowItemExamineMessage_constShowItemExamineMessage.cpp
// FUNCTION: 0x0071FDC0
ShowItemExamineMessage::ShowItemExamineMessage(const ShowItemExamineMessage &other)
    : Messages::Message(other), name(other.name)
{
    flag20 = other.flag20;
    flag21 = other.flag21;
}

// From src/Messaging/0x0071FE30_ShowItemExamineMessage_Create.cpp
// FUNCTION: 0x0071FE30
void *ShowItemExamineMessage::Create()
{
    return new ShowItemExamineMessage();
}

// From src/Messaging/0x0071FEA0_ShowItemExamineMessage_GetType.cpp
// FUNCTION: 0x0071FEA0
void *ShowItemExamineMessage::GetType()
{
    if ((ShowItemExamineMessage::GetType::s_guard & 1) == 0)
    {
        ShowItemExamineMessage::GetType::s_guard = ShowItemExamineMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0071FED0_ShowItemExamineMessage_Clone.cpp
// FUNCTION: 0x0071FED0
void *ShowItemExamineMessage::Clone()
{
    return new ShowItemExamineMessage(*this);
}

// From src/Messaging/0x0071FF40_ShowItemExamineMessage_InitType.cpp
// FUNCTION: 0x0071FF40
void ShowItemExamineMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0071FF60_ShowItemExamineMessage_Read.cpp
// FUNCTION: 0x0071FF60
void ShowItemExamineMessage::Read(void *stream)
{
    ((Archive *)stream)->Slot5(&this->name);
    ((Archive *)stream)->Slot13(&this->flag20);
    ((Archive *)stream)->Slot13(&this->flag21);
}

// From src/Messaging/0x0071FFA0_ShowItemExamineMessage_GetName.cpp
// FUNCTION: 0x0071FFA0
void *ShowItemExamineMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowItemExamineMessage");
    return &s_name;
}
