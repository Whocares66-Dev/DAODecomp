// The original translation unit of the object 0x00735B30..0x00736140 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenResetCreatureMessage.h"
#include "CharGenSaveInfoMessage.h"
#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectNameMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "CharGenSelectSpecializationMessage.h"
#include "CharGenStartAppearanceSceneMessage.h"
#include "CharGenUploadInfoMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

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
