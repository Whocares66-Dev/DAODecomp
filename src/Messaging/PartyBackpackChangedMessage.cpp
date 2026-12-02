// The original translation unit of the object 0x007306D0..0x007309D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PartyBackpackChangedMessage.h"
#include "ECBase/ECString.h"

#include "PartyPlotItemsChangedMessage.h"

int __cdecl atexit(void(__cdecl *func)(void));

void __cdecl FUN_00ad7850();

#include "ContainerChangedMessage.h"

#include "SelectedGUICharacterChangedMessage.h"

#include "SetItemListFilterMessage.h"

#include "ClearNewlyAcquiredFlagMessage.h"

#include "SetBackpackSortMessage.h"

// From src/Messaging/0x007306D0_PartyBackpackChangedMessage_Create.cpp
// FUNCTION: 0x007306D0
void *PartyBackpackChangedMessage::Create()
{
    return new PartyBackpackChangedMessage();
}

// From src/Messaging/0x00730730_PartyPlotItemsChangedMessage_Create.cpp
// FUNCTION: 0x00730730
void *PartyPlotItemsChangedMessage::Create()
{
    return new PartyPlotItemsChangedMessage();
}

// From src/Messaging/0x00730790_ContainerChangedMessage_Create.cpp
// FUNCTION: 0x00730790
void *ContainerChangedMessage::Create()
{
    return new ContainerChangedMessage();
}

// From src/Messaging/0x007307F0_SelectedGUICharacterChangedMessage_Create.cpp
// FUNCTION: 0x007307F0
void *SelectedGUICharacterChangedMessage::Create()
{
    return new SelectedGUICharacterChangedMessage();
}

// From src/Messaging/0x00730850_SetItemListFilterMessage_Create.cpp
// FUNCTION: 0x00730850
void *SetItemListFilterMessage::Create()
{
    return new SetItemListFilterMessage();
}

// From src/Messaging/0x007308D0_ClearNewlyAcquiredFlagMessage_Create.cpp
// FUNCTION: 0x007308D0
void *ClearNewlyAcquiredFlagMessage::Create()
{
    return new ClearNewlyAcquiredFlagMessage();
}

// From src/Messaging/0x00730950_SetBackpackSortMessage_Create.cpp
// FUNCTION: 0x00730950
void *SetBackpackSortMessage::Create()
{
    return new SetBackpackSortMessage();
}
