#include "SaveGameMessage.h"

Messages::ClassInfo SaveGameMessage::s_classInfo = {-1, 0};
unsigned int SaveGameMessage::GetType::s_guard;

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
    virtual void Slot9(void *p);
};

// From src/Messaging/0x005D4110_SaveGameMessage_SaveGameMessage.cpp
// FUNCTION: 0x005D4110
SaveGameMessage::SaveGameMessage() : Messages::GameMessage(), saveField4(0), saveField8(0), name()
{
}

// From src/Messaging/0x005D4170_SaveGameMessage_GetType.cpp
// FUNCTION: 0x005D4170
void *SaveGameMessage::GetType()
{
    if ((SaveGameMessage::GetType::s_guard & 1) == 0)
    {
        SaveGameMessage::GetType::s_guard = SaveGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D41B0_SaveGameMessage_InitType.cpp
// FUNCTION: 0x005D41B0
void SaveGameMessage::InitType()
{
    if ((SaveGameMessage::GetType::s_guard & 1) == 0)
    {
        SaveGameMessage::GetType::s_guard = SaveGameMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x005D4210_SaveGameMessage_Read.cpp
// FUNCTION: 0x005D4210
void SaveGameMessage::Read(void *stream)
{
    Archive *ar = (Archive *)stream;
    ar->Slot9(&this->saveField4);
    ar->Slot9(&this->saveField8);
    ar->Slot5(&this->name);
}

// From
// src/Messaging/0x005D4250_SaveGameMessage_SaveGameMessage_constSaveGameMessage.cpp
// FUNCTION: 0x005D4250
SaveGameMessage::SaveGameMessage(const SaveGameMessage &other)
    : Messages::GameMessage(other), saveField4(other.saveField4), saveField8(other.saveField8), name(other.name)
{
}

// From src/Messaging/0x005D4CF0_SaveGameMessage_Clone.cpp
// FUNCTION: 0x005D4CF0
void *SaveGameMessage::Clone()
{
    return new SaveGameMessage(*this);
}

// From src/Messaging/0x005D4D60_SaveGameMessage_GetName.cpp
// FUNCTION: 0x005D4D60
void *SaveGameMessage::GetName()
{
    static ECBase::ECString s_name(L"SaveGameMessage");
    return &s_name;
}

// From src/Messaging/0x00777B60_SaveGameMessage_Create.cpp
// FUNCTION: 0x00777B60
void *SaveGameMessage::Create()
{
    return new SaveGameMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SaveGameMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveGameMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveGameMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SaveGameMessage::vf20(int,int,int,int)
{}
