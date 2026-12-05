// The original translation unit of the object 0x007FBF70..0x007FCA90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "CharGenStartMessage.h"
#include "ECBase/ECString.h"

#include "ResetMessage.h"

#include "CharGenEndMessage.h"

#include "CharGenAssignAttributeMessage.h"

#include "CharGenAssignAbilityMessage.h"
#include "AutoLevelUpMessage.h"
#include "Messages/DataStream.h"

Messages::ClassInfo CharGenStartMessage::s_classInfo = {-1, 0};

unsigned int CharGenStartMessage::GetType::s_guard;

Messages::ClassInfo CharGenEndMessage::s_classInfo = {-1, 0};

unsigned int CharGenEndMessage::GetType::s_guard;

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

// From src/Messaging/0x007FBF70_CharGenStartMessage_GetType.cpp
// FUNCTION: 0x007FBF70
void *CharGenStartMessage::GetType()
{
    if ((CharGenStartMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartMessage::GetType::s_guard = CharGenStartMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FBFB0_CharGenStartMessage_InitType.cpp
// FUNCTION: 0x007FBFB0
void CharGenStartMessage::InitType()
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

// From src/Messaging/0x007FC010_CharGenStartMessage_GetName.cpp
// FUNCTION: 0x007FC010
void *CharGenStartMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenStartMessage");
    return &s_name;
}

// From src/Messaging/0x007FC550_CharGenStartMessage_Create.cpp
// FUNCTION: 0x007FC550
void *CharGenStartMessage::Create()
{
    CharGenStartMessage *result = 0;
    CharGenStartMessage *p = new CharGenStartMessage();
    result = p;
    return result;
}

// From src/Messaging/0x007FC5D0_ResetMessage_Create.cpp
// FUNCTION: 0x007FC5D0
void *ResetMessage::Create()
{
    return new ResetMessage();
}

// From src/Messaging/0x007FC630_CharGenEndMessage_Create.cpp
// FUNCTION: 0x007FC630
void *CharGenEndMessage::Create()
{
    return new CharGenEndMessage();
}

// From src/Messaging/0x007FC6B0_CharGenAssignAttributeMessage_Create.cpp
// FUNCTION: 0x007FC6B0
void *CharGenAssignAttributeMessage::Create()
{
    CharGenAssignAttributeMessage *p = new CharGenAssignAttributeMessage();
    return p;
}

// From src/Messaging/0x007FC730_CharGenAssignAbilityMessage_Create.cpp
// FUNCTION: 0x007FC730
void *CharGenAssignAbilityMessage::Create()
{
    return new CharGenAssignAbilityMessage();
}

// From src/Messaging/0x007FC7B0_AutoLevelUpMessage_Create.cpp
// FUNCTION: 0x007FC7B0
void *AutoLevelUpMessage::Create()
{
    return new AutoLevelUpMessage();
}

// From src/Messaging/0x007FC830_CharGenStartMessage_Clone.cpp
// FUNCTION: 0x007FC830
void *CharGenStartMessage::Clone()
{
    return new CharGenStartMessage(*this);
}

// From src/Messaging/0x007FC8A0_CharGenEndMessage_Clone.cpp
// FUNCTION: 0x007FC8A0
void *CharGenEndMessage::Clone()
{
    return new CharGenEndMessage(*this);
}

// From src/Messaging/0x007FC920_CharGenAssignAttributeMessage_Clone.cpp
// FUNCTION: 0x007FC920
void *CharGenAssignAttributeMessage::Clone()
{
    return new CharGenAssignAttributeMessage(*this);
}

// From src/Messaging/0x007FC9A0_CharGenAssignAbilityMessage_Clone.cpp
// FUNCTION: 0x007FC9A0
void *CharGenAssignAbilityMessage::Clone()
{
    return new CharGenAssignAbilityMessage(*this);
}

// From src/Messaging/0x007FCA20_ResetMessage_Clone.cpp
// FUNCTION: 0x007FCA20
void *ResetMessage::Clone()
{
    return new ResetMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenStartMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenStartMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007738C0
void CharGenStartMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&isLevelUp);
}
