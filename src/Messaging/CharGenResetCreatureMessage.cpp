// The original translation unit of the object 0x00736140..0x00736680 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenResetCreatureMessage.h"
#include "ECBase/ECString.h"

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
