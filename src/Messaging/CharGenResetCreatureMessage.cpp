// The original translation unit of the object 0x007346E0..0x00736680 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "CharGenResetCreatureMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

#include "CharGenSelectGenderMessage.h"

#include "CharGenSelectRaceMessage.h"

#include "CharGenSelectClassMessage.h"

#include "CharGenSelectSpecializationMessage.h"

#include "CharGenSelectBackgroundMessage.h"

#include "CharGenStartAppearanceSceneMessage.h"

#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "CharGenSelectNameMessage.h"
#include "CharGenUploadInfoMessage.h"
#include "CharGenSaveInfoMessage.h"

Messages::ClassInfo CharGenResetCreatureMessage::s_classInfo = {-1, 0};
unsigned int CharGenResetCreatureMessage::GetType::s_guard;

__forceinline CharGenSelectGenderMessage::CharGenSelectGenderMessage()
{
    creatureId = 0;
    previousGenderId = 0;
    genderId = 0;
    rebuildPaperdoll = 0;
}

__forceinline CharGenSelectRaceMessage::CharGenSelectRaceMessage()
{
    creatureId = 0;
    previousRaceId = 0;
    raceId = 0;
    rebuildPaperdoll = 0;
}

__forceinline CharGenSelectClassMessage::CharGenSelectClassMessage()
    : creatureId(0), previousClassId(0), classId(0), rebuildPaperdoll(0)
{
}

__forceinline CharGenSelectBackgroundMessage::CharGenSelectBackgroundMessage()
{
    creatureId = 0;
    previousBackgroundId = 0;
    backgroundId = 0;
    rebuildPaperdoll = 0;
}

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

int __cdecl atexit(void(__cdecl *func)(void));

// From src/Messaging/0x007346E0_CharGenResetCreatureMessage_GetType.cpp
// FUNCTION: 0x007346E0
void *CharGenResetCreatureMessage::GetType()
{
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0)
    {
        CharGenResetCreatureMessage::GetType::s_guard = CharGenResetCreatureMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734720_CharGenResetCreatureMessage_InitType.cpp
// FUNCTION: 0x00734720
void CharGenResetCreatureMessage::InitType()
{
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0)
    {
        CharGenResetCreatureMessage::GetType::s_guard = CharGenResetCreatureMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00734780_CharGenResetCreatureMessage_GetName.cpp
// FUNCTION: 0x00734780
void *CharGenResetCreatureMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenResetCreatureMessage");
    return &s_name;
}

// From src/Messaging/0x00735B30_CharGenResetCreatureMessage_Create.cpp
// FUNCTION: 0x00735B30
void *CharGenResetCreatureMessage::Create()
{
    return new CharGenResetCreatureMessage();
}

// From src/Messaging/0x00735B90_CharGenSelectGenderMessage_Create.cpp
// FUNCTION: 0x00735B90
void *CharGenSelectGenderMessage::Create()
{
    return new CharGenSelectGenderMessage();
}

// From src/Messaging/0x00735C10_CharGenSelectRaceMessage_Create.cpp
// FUNCTION: 0x00735C10
void *CharGenSelectRaceMessage::Create()
{
    return new CharGenSelectRaceMessage();
}

// From src/Messaging/0x00735C90_CharGenSelectClassMessage_Create.cpp
// FUNCTION: 0x00735C90
void *CharGenSelectClassMessage::Create()
{
    return new CharGenSelectClassMessage();
}

// From src/Messaging/0x00735D10_CharGenSelectSpecializationMessage_Create.cpp
// FUNCTION: 0x00735D10
void *CharGenSelectSpecializationMessage::Create()
{
    return new CharGenSelectSpecializationMessage();
}

// From src/Messaging/0x00735D90_CharGenSelectBackgroundMessage_Create.cpp
// FUNCTION: 0x00735D90
void *CharGenSelectBackgroundMessage::Create()
{
    CharGenSelectBackgroundMessage *p = new CharGenSelectBackgroundMessage();
    return p;
}

// From src/Messaging/0x00735E10_CharGenStartAppearanceSceneMessage_Create.cpp
// FUNCTION: 0x00735E10
void *CharGenStartAppearanceSceneMessage::Create(void)
{
    return new CharGenStartAppearanceSceneMessage();
}

// From
// src/Messaging/0x00735E90_CharGenSelectAppearanceAndSoundSetMessage_Create.cpp
// FUNCTION: 0x00735E90
void *CharGenSelectAppearanceAndSoundSetMessage::Create()
{
    return new CharGenSelectAppearanceAndSoundSetMessage();
}

// From src/Messaging/0x00735F00_CharGenSelectNameMessage_Create.cpp
// FUNCTION: 0x00735F00
void *CharGenSelectNameMessage::Create()
{
    return new CharGenSelectNameMessage();
}

// From src/Messaging/0x00735F80_CharGenUploadInfoMessage_Create.cpp
// FUNCTION: 0x00735F80
Messages::Message *CharGenUploadInfoMessage::Create()
{
    return new CharGenUploadInfoMessage();
}

// From src/Messaging/0x00735FE0_CharGenSaveInfoMessage_Create.cpp
// FUNCTION: 0x00735FE0
Messages::Message *CharGenSaveInfoMessage::Create()
{
    return new CharGenSaveInfoMessage();
}

// From src/Messaging/0x00736140_CharGenResetCreatureMessage_Clone.cpp
// FUNCTION: 0x00736140
void *CharGenResetCreatureMessage::Clone()
{
    return new CharGenResetCreatureMessage(*this);
}

// From src/Messaging/0x007361B0_CharGenSelectGenderMessage_Clone.cpp
// FUNCTION: 0x007361B0
void *CharGenSelectGenderMessage::Clone()
{
    return new CharGenSelectGenderMessage(*this);
}

// From src/Messaging/0x00736230_CharGenSelectRaceMessage_Clone.cpp
// FUNCTION: 0x00736230
void *CharGenSelectRaceMessage::Clone()
{
    return new CharGenSelectRaceMessage(*this);
}

// From src/Messaging/0x007362B0_CharGenSelectClassMessage_Clone.cpp
// FUNCTION: 0x007362B0
void *CharGenSelectClassMessage::Clone()
{
    return new CharGenSelectClassMessage(*this);
}

// From src/Messaging/0x00736330_CharGenSelectSpecializationMessage_Clone.cpp
// FUNCTION: 0x00736330
void *CharGenSelectSpecializationMessage::Clone()
{
    return new CharGenSelectSpecializationMessage(*this);
}

// From src/Messaging/0x007363B0_CharGenSelectBackgroundMessage_Clone.cpp
// FUNCTION: 0x007363B0
void *CharGenSelectBackgroundMessage::Clone()
{
    return new CharGenSelectBackgroundMessage(*this);
}

// From src/Messaging/0x00736430_CharGenStartAppearanceSceneMessage_Clone.cpp
// FUNCTION: 0x00736430
void *CharGenStartAppearanceSceneMessage::Clone()
{
    return new CharGenStartAppearanceSceneMessage(*this);
}

// From
// src/Messaging/0x007364A0_CharGenSelectAppearanceAndSoundSetMessage_Clone.cpp
// FUNCTION: 0x007364A0
void *CharGenSelectAppearanceAndSoundSetMessage::Clone()
{
    return new CharGenSelectAppearanceAndSoundSetMessage(*this);
}

// From src/Messaging/0x00736530_CharGenSelectNameMessage_Clone.cpp
// FUNCTION: 0x00736530
void *CharGenSelectNameMessage::Clone()
{
    return new CharGenSelectNameMessage(*this);
}

// From src/Messaging/0x007365A0_CharGenUploadInfoMessage_Clone.cpp
// FUNCTION: 0x007365A0
void *CharGenUploadInfoMessage::Clone()
{
    return new CharGenUploadInfoMessage(*this);
}

// From src/Messaging/0x00736610_CharGenSaveInfoMessage_Clone.cpp
// FUNCTION: 0x00736610
void *CharGenSaveInfoMessage::Clone()
{
    return new CharGenSaveInfoMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenResetCreatureMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenResetCreatureMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenResetCreatureMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenResetCreatureMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenResetCreatureMessage::vf20(int, int, int, int)
{
}
