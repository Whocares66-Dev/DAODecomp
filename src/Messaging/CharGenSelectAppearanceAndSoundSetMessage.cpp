#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSelectAppearanceAndSoundSetMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard;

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
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11(void *p);
};

// From
// src/Messaging/0x00734F20_CharGenSelectAppearanceAndSoundSetMessage_CharGenSelectAppearanceAndSoundSetMess.cpp
// FUNCTION: 0x00734F20
CharGenSelectAppearanceAndSoundSetMessage::CharGenSelectAppearanceAndSoundSetMessage()
    : Messages::GameMessage(), creatureId(0), appearanceId(0)
{
}

// From
// src/Messaging/0x00734F80_CharGenSelectAppearanceAndSoundSetMessage_GetType.cpp
// FUNCTION: 0x00734F80
void *CharGenSelectAppearanceAndSoundSetMessage::GetType()
{
    if ((CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard =
            CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00734FC0_CharGenSelectAppearanceAndSoundSetMessage_InitType.cpp
// FUNCTION: 0x00734FC0
void CharGenSelectAppearanceAndSoundSetMessage::InitType()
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

// From
// src/Messaging/0x00735020_CharGenSelectAppearanceAndSoundSetMessage_Read.cpp
// FUNCTION: 0x00735020
void CharGenSelectAppearanceAndSoundSetMessage::Read(void *stream)
{
    ((Archive *)stream)->Slot8(&this->creatureId);
    ((Archive *)stream)->Slot8(&this->appearanceId);
    ((Archive *)stream)->Slot5(&this->name);
}

// From
// src/Messaging/0x00735060_CharGenSelectAppearanceAndSoundSetMessage_GetName.cpp
// FUNCTION: 0x00735060
void *CharGenSelectAppearanceAndSoundSetMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectAppearanceAndSoundSetMessage");
    return &s_name;
}

// From
// src/Messaging/0x007350D0_CharGenSelectAppearanceAndSoundSetMessage_CharGenSelectAppearanceAndSoundSetMess.cpp
// FUNCTION: 0x007350D0
CharGenSelectAppearanceAndSoundSetMessage::CharGenSelectAppearanceAndSoundSetMessage(
    const CharGenSelectAppearanceAndSoundSetMessage &other)
    : Messages::GameMessage(other), creatureId(other.creatureId), appearanceId(other.appearanceId), name(other.name)
{
}

// From
// src/Messaging/0x00735E90_CharGenSelectAppearanceAndSoundSetMessage_Create.cpp
// FUNCTION: 0x00735E90
void *CharGenSelectAppearanceAndSoundSetMessage::Create()
{
    return new CharGenSelectAppearanceAndSoundSetMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectAppearanceAndSoundSetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectAppearanceAndSoundSetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectAppearanceAndSoundSetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectAppearanceAndSoundSetMessage::vf20(int, int, int, int)
{
}
