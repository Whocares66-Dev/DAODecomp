// The original translation unit of the object 0x00722AA0..0x00722B10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUIContentManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "ECBase/ECString.h"
#include "SmartData/TokenManager.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "AddInsManager.h"
#include "PopupData.h"
#include "Stub.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AddInDetailsMessage.h"
#include "AddInDisableMessage.h"
#include "AddInEnableMessage.h"
#include "AddInStatusMessage.h"
#include "GoToRedeemCodeMessage.h"
#include "GUIPRCDialogResultMessage.h"
#include "LocString.h"
#include "ECBase/ECDynArray.h"

namespace Messages
{
bool Send(void *message, void *receiver);

}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

void __fastcall OpenWebPage(OnlineFeatures *self, ECBase::ECString url);

#include "GUI/GUILogin.h"
#include "IGUISystem.h"

extern CClientExoApp *g_clientExoApp;

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

class PRCInstalledContent;

typedef ECBase::ECDynArray<PRCInstalledContent *> ContentArray;

static __forceinline PRCInstalledContent *&ContentAt(ContentArray *a, unsigned n)
{
    if (!(n < a->InlineSize()))
        _invalid_parameter_noinfo();
    PRCInstalledContent **slot = &a->RawFirstRef()[n];
    _ReadWriteBarrier();
    return *slot;
}

static __forceinline PRCInstalledContent *&ContentIndex(ContentArray *a, unsigned n)
{
    if (!(n < a->InlineSize()))
        _invalid_parameter_noinfo();
    if (n < a->InlineSize())
        return ContentAt(a, n);
    return ContentArray::s_default;
}

// FUNCTION: 0x00722AA0
GUI::GUIContentManager::~GUIContentManager()
{
}

// FUNCTION: 0x00722AC0
void GUI::GUIContentManager::OnShow()
{
    RefreshData();
    GUIScene::OnShow();
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDetailsMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723B20;

template <> inline Handler_0x00723B20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInDetailsMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInDetailsMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInEnableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723BA0;

template <> inline Handler_0x00723BA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInEnableMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInEnableMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDisableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723C20;

template <> inline Handler_0x00723C20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInDisableMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInDisableMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInStatusMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723CA0;

template <> inline Handler_0x00723CA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInStatusMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInStatusMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GoToRedeemCodeMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723D20;

template <> inline Handler_0x00723D20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::GoToRedeemCodeMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GUIPRCDialogResultMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723DA0;

template <> inline Handler_0x00723DA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::GUIPRCDialogResultMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage;
}

#pragma warning(disable : 4716)

// From
// src/GUI/0x00722AF0_GUI_GUIContentManager_HandleMessage_AddInStatusMessage.cpp
// FUNCTION: 0x00722AF0
bool GUI::GUIContentManager::HandleMessage_AddInStatusMessage(const AddInStatusMessage &message)
{
    EclipseGame::Get()->GetAddInManager()->IsEnabled((ECBase::ECString *)&message.name);
    return true;
}

// the exe folds this trivial body with Stub::ReturnTrue_4 (0x00722AE0)
bool GUI::GUIContentManager::HandleMessage_AddInDetailsMessage(AddInDetailsMessage const &)
{
    return 1;
}

// the exe folds this body with GUI::GUITactics::Close (0x0072DB00)
void GUI::GUIContentManager::Close()
{
    GUIScene::Close();
}
