// The original translation unit of the object 0x007FC550..0x007FC830 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenStartMessage.h"
#include "ECBase/ECString.h"

#include "ResetMessage.h"

#include "CharGenEndMessage.h"

#include "CharGenAssignAttributeMessage.h"

#include "CharGenAssignAbilityMessage.h"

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

#include "AutoLevelUpMessage.h"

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

#include "Messages/DataStream.h"

// the exe folds this body with 0x007738C0
void CharGenStartMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&isLevelUp);
}
