#include "PCH/GUIPCH.h"
#include "SaveGameMessage.h"

// File-scope constants in .rdata (0x00B00080..0x00B00093) immediately preceding SaveGameMessage's vftable.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const unsigned __int64 kSaveGameBudgetHighUs = 200000ULL; // 0x00B00080
extern const unsigned __int64 kSaveGameBudgetLowUs = 50000ULL;   // 0x00B00088
extern const float kSaveGameMathPi = 3.1415927f;                 // 0x00B00090

Messages::ClassInfo SaveGameMessage::s_classInfo = {-1, 0};
unsigned int SaveGameMessage::GetType::s_guard;

#include "Messages/DataStream.h"

// From src/Messaging/0x005D4110_SaveGameMessage_SaveGameMessage.cpp
// FUNCTION: 0x005D4110
SaveGameMessage::SaveGameMessage() : Messages::GameMessage(), slot(0), kind(0), name()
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
    Messages::DataStream *ar = (Messages::DataStream *)stream;
    ar->ReadInt32(&this->slot);
    ar->ReadInt32(&this->kind);
    ar->ReadString(&this->name);
}

// From
// src/Messaging/0x005D4250_SaveGameMessage_SaveGameMessage_constSaveGameMessage.cpp
// FUNCTION: 0x005D4250
SaveGameMessage::SaveGameMessage(const SaveGameMessage &other)
    : Messages::GameMessage(other), slot(other.slot), kind(other.kind), name(other.name)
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SaveGameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveGameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveGameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SaveGameMessage::vf20(int, int, int, int)
{
}
