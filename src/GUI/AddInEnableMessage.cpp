// The original translation unit of the object 0x00722B10..0x00722E00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "AddInDetailsMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"
#include "AddInStatusMessage.h"

#include "GUI/GUIContentManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "SmartData/TokenManager.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "AddInsManager.h"
#include "PopupData.h"
#include "PRCInstalledContent.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AddInDisableMessage.h"
#include "AddInEnableMessage.h"
#include "GoToRedeemCodeMessage.h"
#include "GUIPRCDialogResultMessage.h"
#include "LocString.h"
#include "ECBase/ECDynArray.h"
#include "GUI/GUILogin.h"
#include "IGUISystem.h"

namespace Messages
{
bool Send(void *message, void *receiver);

}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

void __fastcall OpenWebPage(OnlineFeatures *self, ECBase::ECString url);

extern CClientExoApp *g_clientExoApp;

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

class PRCInstalledContent;

typedef ECBase::ECDynArray<PRCInstalledContent *> ContentArray;

#include "ListItemLocation.h"
#include <vector>
#include "ListItemIteratorImpl.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "ItemLocation.h"
#include "Gff4/Template.h"
#include "ItemLocationKey.h"
#include "ECBase/ECDynArrayOps.h"

extern unsigned int g_inventoryFlags;

class FlagGuard
{
  public:
    unsigned int saved;
    FlagGuard() : saved(g_inventoryFlags)
    {
        g_inventoryFlags = g_inventoryFlags | 0x46;
    }
    ~FlagGuard()
    {
        g_inventoryFlags = saved;
    }
};

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDetailsMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723B20;

template <> inline Handler_0x00723B20::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_AddInDetailsMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInEnableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723BA0;

template <> inline Handler_0x00723BA0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_AddInEnableMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDisableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723C20;

template <> inline Handler_0x00723C20::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_AddInDisableMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInStatusMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723CA0;

template <> inline Handler_0x00723CA0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_AddInStatusMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GoToRedeemCodeMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723D20;

template <> inline Handler_0x00723D20::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GUIPRCDialogResultMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723DA0;

template <> inline Handler_0x00723DA0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage);
}

#pragma warning(disable : 4716)

// From src/Messaging/0x00722B10_AddInEnableMessage_Create.cpp
// FUNCTION: 0x00722B10
void *AddInEnableMessage::Create()
{
    return new AddInEnableMessage();
}

// From src/Messaging/0x00722B90_AddInDisableMessage_Create.cpp
// FUNCTION: 0x00722B90
void *AddInDisableMessage::Create()
{
    return new AddInDisableMessage();
}

// From src/Messaging/0x00722C10_AddInDetailsMessage_Create.cpp
// FUNCTION: 0x00722C10
void *AddInDetailsMessage::Create()
{
    return new AddInDetailsMessage();
}

// From src/Messaging/0x00722C80_AddInStatusMessage_Create.cpp
// FUNCTION: 0x00722C80
void *AddInStatusMessage::Create()
{
    return new AddInStatusMessage();
}

// From src/Messaging/0x00722CF0_GoToRedeemCodeMessage_Create.cpp
// FUNCTION: 0x00722CF0
void *GoToRedeemCodeMessage::Create()
{
    return new GoToRedeemCodeMessage();
}

// From src/Messaging/0x00722D50_GUIPRCDialogResultMessage_Create.cpp
// FUNCTION: 0x00722D50
void *GUIPRCDialogResultMessage::Create()
{
    return new GUIPRCDialogResultMessage();
}
