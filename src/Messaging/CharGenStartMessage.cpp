// CharGen messages (0x007FBF70..0x007FCA20): all five messages share their Create() and Clone() waves here.

#include "PCH/GUIPCH.h"
#include "CharGenStartMessage.h"
#include "ECBase/ECString.h"
#include "ResetMessage.h"
#include "CharGenEndMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenAssignAbilityMessage.h"
#include "AutoLevelUpMessage.h"
#include "Messages/DataStream.h"
#include "PerformAbilityMessage.h"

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

// From src/Messaging/0x007FC080_CharGenEndMessage_GetType.cpp
// FUNCTION: 0x007FC080
void *CharGenEndMessage::GetType()
{
    if ((CharGenEndMessage::GetType::s_guard & 1) == 0)
    {
        CharGenEndMessage::GetType::s_guard = CharGenEndMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC0C0_CharGenEndMessage_InitType.cpp
// FUNCTION: 0x007FC0C0
void CharGenEndMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// the exe folds this body with 0x007738C0
void CharGenStartMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&isLevelUp);
}

// FUNCTION: 0x007FC120
void PerformAbilityMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&abilityId);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
}

// From src/Messaging/0x007FC160_CharGenEndMessage_GetName.cpp
// FUNCTION: 0x007FC160
void *CharGenEndMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenEndMessage");
    return &s_name;
}

Messages::ClassInfo CharGenAssignAttributeMessage::s_classInfo = {-1, 0};

unsigned int CharGenAssignAttributeMessage::GetType::s_guard;

// From src/Messaging/0x007FC1D0_CharGenAssignAttributeMessage_GetType.cpp
// FUNCTION: 0x007FC1D0
void *CharGenAssignAttributeMessage::GetType()
{
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC210_CharGenAssignAttributeMessage_InitType.cpp
// FUNCTION: 0x007FC210
void CharGenAssignAttributeMessage::InitType()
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

// From src/Messaging/0x007FC270_CharGenAssignAttributeMessage_GetName.cpp
// FUNCTION: 0x007FC270
void *CharGenAssignAttributeMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenAssignAttributeMessage");
    return &s_name;
}

Messages::ClassInfo CharGenAssignAbilityMessage::s_classInfo = {-1, 0};

unsigned int CharGenAssignAbilityMessage::GetType::s_guard;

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

// the exe folds this body with 0x007FC120
void CharGenEndMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&isLevelUp);
    input->ReadUInt32(&confirmed);
}

// the exe folds this body with 0x00773BD0
void CharGenAssignAttributeMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&attributeId);
    input->ReadInt32(&attributeDelta);
}

// From src/Messaging/0x007FC380_CharGenAssignAbilityMessage_Read.cpp
// FUNCTION: 0x007FC380
void CharGenAssignAbilityMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadUInt32(&creatureId);
    ((Messages::DataStream *)stream)->ReadInt32(&abilityId);
    ((Messages::DataStream *)stream)->ReadInt32(&abilityType);
}

// From src/Messaging/0x007FC3C0_CharGenAssignAbilityMessage_GetName.cpp
// FUNCTION: 0x007FC3C0
void *CharGenAssignAbilityMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenAssignAbilityMessage");
    return &s_name;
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

// The original translation unit of the object 0x007FC080..0x007FC1D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

Messages::ClassInfo ResetMessage::s_classInfo = {-1, 0};

unsigned int ResetMessage::GetType::s_guard;

// From src/Messaging/0x007FC430_ResetMessage_GetType.cpp
// FUNCTION: 0x007FC430
void *ResetMessage::GetType()
{
    if ((ResetMessage::GetType::s_guard & 1) == 0)
    {
        ResetMessage::GetType::s_guard = ResetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC470_ResetMessage_InitType.cpp
// FUNCTION: 0x007FC470
void ResetMessage::InitType()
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

// From src/Messaging/0x007FC4D0_ResetMessage_GetName.cpp
// FUNCTION: 0x007FC4D0
void *ResetMessage::GetName()
{
    static ECBase::ECString s_name(L"ResetMessage");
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenEndMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CharGenEndMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenEndMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenEndMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenEndMessage::vf20(int, int, int, int)
{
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenAssignAttributeMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAttributeMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAttributeMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenAssignAttributeMessage::vf20(int, int, int, int)
{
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenAssignAbilityMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAbilityMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenAssignAbilityMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenAssignAbilityMessage::vf20(int, int, int, int)
{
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
void ResetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ResetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ResetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ResetMessage::vf20(int, int, int, int)
{
}
