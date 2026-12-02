// The original translation unit of the object 0x004B2EF0..0x004B3330 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RefreshBalanceAndEntitlementsMessage.h"
#include "ECBase/ECString.h"

#include "BuyDownloadMessage.h"

#include "InstallContentMessage.h"

#include "DisplayInformationDialogMessage.h"

#include "RetryDownloadOrInstallMessage.h"

#include "OpenTechnicalHelpMessage.h"

#include "SetOfferSeenMessage.h"

#include "SetAddInSeenMessage.h"

#include "UpdateGameMessage.h"

int __cdecl atexit(void(__cdecl *func)(void));

// From src/Messaging/0x004B2EF0_RefreshBalanceAndEntitlementsMessage_Create.cpp
// FUNCTION: 0x004B2EF0
void *RefreshBalanceAndEntitlementsMessage::Create()
{
    RefreshBalanceAndEntitlementsMessage *p = new RefreshBalanceAndEntitlementsMessage();
    return p;
}

// From src/Messaging/0x004B2F50_BuyDownloadMessage_Create.cpp
// FUNCTION: 0x004B2F50
void *BuyDownloadMessage::Create()
{
    return new BuyDownloadMessage();
}

// From src/Messaging/0x004B2FC0_InstallContentMessage_Create.cpp
// FUNCTION: 0x004B2FC0
void *InstallContentMessage::Create()
{
    return new InstallContentMessage();
}

// From src/Messaging/0x004B3040_DisplayInformationDialogMessage_Create.cpp
// FUNCTION: 0x004B3040
void *DisplayInformationDialogMessage::Create()
{
    return new DisplayInformationDialogMessage();
}

// From src/Messaging/0x004B30C0_RetryDownloadOrInstallMessage_Create.cpp
// FUNCTION: 0x004B30C0
void *RetryDownloadOrInstallMessage::Create()
{
    return new RetryDownloadOrInstallMessage();
}

// From src/Messaging/0x004B3140_OpenTechnicalHelpMessage_Create.cpp
// FUNCTION: 0x004B3140
void *OpenTechnicalHelpMessage::Create()
{
    return new OpenTechnicalHelpMessage();
}

// From src/Messaging/0x004B31A0_SetOfferSeenMessage_Create.cpp
// FUNCTION: 0x004B31A0
void *SetOfferSeenMessage::Create()
{
    return new SetOfferSeenMessage();
}

// From src/Messaging/0x004B3220_SetAddInSeenMessage_Create.cpp
// FUNCTION: 0x004B3220
void *SetAddInSeenMessage::Create()
{
    return new SetAddInSeenMessage();
}

// From src/Messaging/0x004B32A0_UpdateGameMessage_Create.cpp
// FUNCTION: 0x004B32A0
void *UpdateGameMessage::Create()
{
    return new UpdateGameMessage;
}
