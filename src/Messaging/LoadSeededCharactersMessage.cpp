// The original translation unit of the object 0x007FBC10..0x007FBCF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "LoadSeededCharactersMessage.h"
#include "ECBase/ECString.h"

#include "UpdatePaperDollFromSeededCharacterMessage.h"

// From src/Messaging/0x007FBC10_LoadSeededCharactersMessage_Create.cpp
// FUNCTION: 0x007FBC10
void *LoadSeededCharactersMessage::Create()
{
    return new LoadSeededCharactersMessage();
}

// From
// src/Messaging/0x007FBC70_UpdatePaperDollFromSeededCharacterMessage_Create.cpp
// FUNCTION: 0x007FBC70
void *UpdatePaperDollFromSeededCharacterMessage::Create()
{
    return new UpdatePaperDollFromSeededCharacterMessage();
}
