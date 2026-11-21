#include "../../include/SetQuickslotMessage.h"

extern unsigned int DAT_00C1D264;

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void* p);
};

// From src/Messaging/0x0070AD90_SetQuickslotMessage_SetQuickslotMessage.cpp
// FUNCTION: 0x0070AD90
SetQuickslotMessage::SetQuickslotMessage()
    : unk4(0), unk8(0), unkC(0)
{
}

// From src/Messaging/0x0070AE00_SetQuickslotMessage_GetType.cpp
// FUNCTION: 0x0070AE00
void* SetQuickslotMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070AE40_SetQuickslotMessage_InitType.cpp
// FUNCTION: 0x0070AE40
void* SetQuickslotMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x0070AEA0_SetQuickslotMessage_Read.cpp
// FUNCTION: 0x0070AEA0
void SetQuickslotMessage::Read(void* stream)
{
    Archive* s = (Archive*)stream;
    s->Slot8(&this->unk4);
    s->Slot8(&this->unk8);
    s->Slot8(&this->unkC);
    s->Slot5(&this->text10);
    s->Slot5(&this->text2C);
}

// From src/Messaging/0x0070AEF0_SetQuickslotMessage_SetQuickslotMessage_constSetQuickslotMessage.cpp
// FUNCTION: 0x0070AEF0
SetQuickslotMessage::SetQuickslotMessage(const SetQuickslotMessage& other)
    : Messages::GameMessage(other), unk4(other.unk4), unk8(other.unk8), unkC(other.unkC),
      text10(other.text10), text2C(other.text2C)
{
}

// Retain constructor vftable initialization, but omit the unused destructor store.
class __declspec(novtable) SetQuickslotMessage;

// From src/Messaging/0x0070AF80_SetQuickslotMessage_SetQuickslotMessage.cpp
// FUNCTION: 0x0070AF80
SetQuickslotMessage::~SetQuickslotMessage()
{
}

// From src/Messaging/0x0070B130_SetQuickslotMessage_Create.cpp
// FUNCTION: 0x0070B130
void* SetQuickslotMessage::Create()
{
    return new SetQuickslotMessage();
}

// From src/Messaging/0x0070C260_SetQuickslotMessage_Clone.cpp
// FUNCTION: 0x0070C260
void* SetQuickslotMessage::Clone()
{
    return new SetQuickslotMessage(*this);
}

// From src/Messaging/0x0070C2D0_SetQuickslotMessage_GetName.cpp
// FUNCTION: 0x0070C2D0
void* SetQuickslotMessage::GetName()
{
    static std::wstring s_name(L"SetQuickslotMessage");
    return &s_name;
}


