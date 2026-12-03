// The original translation unit of the object 0x00619340..0x00619550 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUILogin.h"
#include "GUI/DialogBoxClosedMessage.h" // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
#include "GUTF8Util.h"
#include "MessageRegistry.h"
#include "DoLoginMessage.h"
#include "Messages/Message.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "LocString.h"
#include "DoLogoutMessage.h"
#include "DoCancelLoginMessage.h"
#include "ErrorResultMessage.h"
#include "BeginAccountCreationFlowMessage.h"
#include "UpdateCountrySelectionMessage.h"
#include "UpdateLanguageSelectionMessage.h"
#include "AcceptTOSMessage.h"
#include "HandleOptionChangesMessage.h"
#include "SetForwardingIdMessage.h"
#include "DoCreateAccountMessage.h"
#include "CancelAccountCreationMessage.h"
#include "ViewTOSMessage.h"
#include "CancelTOSMessage.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientOptions.h"
#include "ContentManager.h"
#include "IGUISystem.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Stub.h"
#include "GUIISOEntry.h"
#include "BuyDownloadMessage.h"
#include "PopupData.h"
#include "CCParty.h"
#include "GameModeController.h"
#include "Notifications.h"

Messages::ClassInfo GUI::GUILogin::s_classInfo = {-1, 0};

#undef GetClassInfo
#undef RegisterClass

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLoginMessage, &GUI::GUILogin::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoLoginMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLoginMessage);
}

extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x00619340
void GUI::GUILogin::SetEmail(ECBase::ECString email)
{
    s110.Set(email);
}

// FUNCTION: 0x006193B0
bool GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage(void *message)
{
    EclipseGame::Get()->GetOnlineFeatures()->BeginAccountCreationFlow();
    return true;
}

// FUNCTION: 0x006193D0
bool GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage(void *message)
{
    i1f0.Set(static_cast< ::UpdateLanguageSelectionMessage *>(message)->languageIndex);
    b288.Set(true);
    return true;
}

// FUNCTION: 0x00619410
bool GUI::GUILogin::HandleMessage_SetForwardingIdMessage(void *message)
{
    s2e0.Set(static_cast< ::SetForwardingIdMessage *>(message)->name);
    return true;
}

// FUNCTION: 0x00619430
void GUI::GUILogin::ResetTOSText()
{
    LocString text(0x5ff2a);
    s230.Set(*text.GetText());
    b278.Set(false);
}

// FUNCTION: 0x006194E0
void GUI::GUILogin::ResetAccountCreationChoices()
{
    i188.Set(0);
    i198.Set(0);
    i1a8.Set(0);
    i1e0.Set(0);
    i1f0.Set(0);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLogoutMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061B8B0;

template <> inline Handler_0x0061B8B0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoLogoutMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLogoutMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCancelLoginMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061B930;

template <> inline Handler_0x0061B930::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoCancelLoginMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoCancelLoginMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ErrorResultMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061B9B0;

template <> inline Handler_0x0061B9B0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const ErrorResultMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_ErrorResultMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, BeginAccountCreationFlowMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BA30;

template <> inline Handler_0x0061BA30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const BeginAccountCreationFlowMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateCountrySelectionMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BAB0;

template <> inline Handler_0x0061BAB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const UpdateCountrySelectionMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateLanguageSelectionMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BB30;

template <> inline Handler_0x0061BB30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const UpdateLanguageSelectionMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, AcceptTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061BBB0;

template <> inline Handler_0x0061BBB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const AcceptTOSMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_AcceptTOSMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, HandleOptionChangesMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BC30;

template <> inline Handler_0x0061BC30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const HandleOptionChangesMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_HandleOptionChangesMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BCB0;

template <> inline Handler_0x0061BCB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const SetForwardingIdMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_SetForwardingIdMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCreateAccountMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061C090;

template <> inline Handler_0x0061C090::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoCreateAccountMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoCreateAccountMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelAccountCreationMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061E3F0;

template <> inline Handler_0x0061E3F0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const CancelAccountCreationMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_CancelAccountCreationMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ViewTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061E470;

template <> inline Handler_0x0061E470::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const ViewTOSMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_ViewTOSMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061E4F0;

template <> inline Handler_0x0061E4F0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const CancelTOSMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_CancelTOSMessage);
}

// The executable leaves the return value unspecified.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)
