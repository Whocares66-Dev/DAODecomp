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
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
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

#undef GetClassInfo
#undef RegisterClass
#define INHERITED_SLOT(method, args)                                                                                   \
    method args;                                                                                                       \
    static const int method##PureSpecifier
#define HasMember(id) INHERITED_SLOT(HasMember, (id))
#define GetMemberId(name) INHERITED_SLOT(GetMemberId, (name))
#undef GetMemberId
#undef HasMember
#undef INHERITED_SLOT

namespace Messages
{
bool Send(void* param_1, void* param_2);
}

template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(
    size_type count);

inline Messages::Private::MessageHandler::MessageHandler() { }

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLoginMessage, &GUI::GUILogin::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoLoginMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLoginMessage);
}

class GUIISOEntry;

namespace SmartData
{
class Observable
{
public:
    virtual ~Observable();
    int pad[2];
};
}

namespace GUI
{
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    AttrString;
}

namespace GUI
{
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    AttrInt;
}

namespace GUI
{
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    AttrBool;
}

namespace GUI
{
typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>
    AttrDyn;
}

// From src/GUI/0x00619340_GUI_GUILogin_SetEmail.cpp

// FUNCTION: 0x00619340
void GUI::GUILogin::SetEmail(ECBase::ECString email)
{
    s110.Set(email);
}

// From src/GUI/0x0061B0E0_GUI_GUILogin_HandleMessage_ErrorResultMessage.cpp
// FUNCTION: 0x0061B0E0
bool GUI::GUILogin::HandleMessage_ErrorResultMessage(const ::ErrorResultMessage& messageRef)
{
    void* message = (void*)&messageRef;
    if (g_clientExoApp != 0) {
        void* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            DialogBoxClosedMessage msg;
            Messages::Send(&msg, sys);
        }
    }
    return true;
}

// From src/GUI/0x0061B760_GUI_GUILogin_SetTOSText.cpp
// FUNCTION: 0x0061B760
void GUI::GUILogin::SetTOSText(void* text)
{
    int len = GUTF8Util::GetLength((const char*)text, -1);
    ECBase::ECString s;
    s.resize(len);
    GUTF8Util::DecodeString((wchar_t*)s.c_str(), (const char*)text, -1);
    s230.Set(s);
    b278.Set(true);
}

// From src/GUI/0x0061B830_GUI_GUILogin_RegisterHandler_DoLoginMessage.cpp
// FUNCTION: 0x0061B830
void GUI::GUILogin::RegisterHandler_DoLoginMessage()
{
    Handler* h = new Handler();
    if ((DoLoginMessage::GetType::s_guard & 1) == 0) {
        DoLoginMessage::GetType::s_guard = DoLoginMessage::GetType::s_guard | 1;
        DoLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&DoLoginMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061C760_GUI_GUILogin_GUILogin.cpp
// FUNCTION: 0x0061C760
GUI::GUILogin::~GUILogin()
{
    ClearCountryList();
    ClearLanguageList();
}

// From src/GUI/0x0061C980_GUI_GUILogin_GetClassInfo.cpp
// FUNCTION: 0x0061C980
Messages::ClassInfo* GUI::GUILogin::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x0061E850_GUI_GUILogin_RegisterMessageHandlers.cpp
// FUNCTION: 0x0061E850
void GUI::GUILogin::RegisterMessageHandlers()
{
    GUILogin* self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_DoLoginMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_DoLogoutMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_DoCancelLoginMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_ErrorResultMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_BeginAccountCreationFlowMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_UpdateCountrySelectionMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_UpdateLanguageSelectionMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_DoCreateAccountMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_CancelAccountCreationMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_ViewTOSMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_CancelTOSMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_AcceptTOSMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_HandleOptionChangesMessage();
    self = (GUILogin*)MessageRegistry::Get();
    self->RegisterHandler_SetForwardingIdMessage();
}

// From src/GUI/0x00619430_GUI_GUILogin_ResetTOSText.cpp
// FUNCTION: 0x00619430
void GUI::GUILogin::ResetTOSText()
{
    LocString text(0x5ff2a);
    s230.Set(*text.GetText());
    b278.Set(false);
}

// From src/GUI/0x0061B8B0_GUI_GUILogin_RegisterHandler_DoLogoutMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLogoutMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061B8B0;
template <> inline Handler_0x0061B8B0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoLogoutMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLogoutMessage);
}

// FUNCTION: 0x0061B8B0
void GUI::GUILogin::RegisterHandler_DoLogoutMessage()
{
    Handler_0x0061B8B0* h = new Handler_0x0061B8B0();
    if ((DoLogoutMessage::GetType::s_guard & 1) == 0) {
        DoLogoutMessage::GetType::s_guard = DoLogoutMessage::GetType::s_guard | 1;
        DoLogoutMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&DoLogoutMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061B930_GUI_GUILogin_RegisterHandler_DoCancelLoginMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCancelLoginMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061B930;
template <> inline Handler_0x0061B930::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoCancelLoginMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoCancelLoginMessage);
}

// FUNCTION: 0x0061B930
void GUI::GUILogin::RegisterHandler_DoCancelLoginMessage()
{
    Handler_0x0061B930* h = new Handler_0x0061B930();
    if ((DoCancelLoginMessage::GetType::s_guard & 1) == 0) {
        DoCancelLoginMessage::GetType::s_guard = DoCancelLoginMessage::GetType::s_guard | 1;
        DoCancelLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&DoCancelLoginMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061B9B0_GUI_GUILogin_RegisterHandler_ErrorResultMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ErrorResultMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061B9B0;
template <> inline Handler_0x0061B9B0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const ErrorResultMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_ErrorResultMessage);
}

// FUNCTION: 0x0061B9B0
void GUI::GUILogin::RegisterHandler_ErrorResultMessage()
{
    Handler_0x0061B9B0* h = new Handler_0x0061B9B0();
    if ((ErrorResultMessage::GetType::s_guard & 1) == 0) {
        ErrorResultMessage::GetType::s_guard = ErrorResultMessage::GetType::s_guard | 1;
        ErrorResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ErrorResultMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061BA30_GUI_GUILogin_RegisterHandler_BeginAccountCreationFlowMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, BeginAccountCreationFlowMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061BA30;
template <> inline Handler_0x0061BA30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const BeginAccountCreationFlowMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage);
}

// FUNCTION: 0x0061BA30
void GUI::GUILogin::RegisterHandler_BeginAccountCreationFlowMessage()
{
    Handler_0x0061BA30* h = new Handler_0x0061BA30();
    if ((BeginAccountCreationFlowMessage::GetType::s_guard & 1) == 0) {
        BeginAccountCreationFlowMessage::GetType::s_guard = BeginAccountCreationFlowMessage::GetType::s_guard | 1;
        BeginAccountCreationFlowMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&BeginAccountCreationFlowMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x0061BAB0_GUI_GUILogin_RegisterHandler_UpdateCountrySelectionMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateCountrySelectionMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061BAB0;
template <> inline Handler_0x0061BAB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const UpdateCountrySelectionMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage);
}

// FUNCTION: 0x0061BAB0
void GUI::GUILogin::RegisterHandler_UpdateCountrySelectionMessage()
{
    Handler_0x0061BAB0* h = new Handler_0x0061BAB0();
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0) {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        UpdateCountrySelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&UpdateCountrySelectionMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x0061BB30_GUI_GUILogin_RegisterHandler_UpdateLanguageSelectionMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateLanguageSelectionMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061BB30;
template <> inline Handler_0x0061BB30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const UpdateLanguageSelectionMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage);
}

// FUNCTION: 0x0061BB30
void GUI::GUILogin::RegisterHandler_UpdateLanguageSelectionMessage()
{
    Handler_0x0061BB30* h = new Handler_0x0061BB30();
    if ((UpdateLanguageSelectionMessage::GetType::s_guard & 1) == 0) {
        UpdateLanguageSelectionMessage::GetType::s_guard = UpdateLanguageSelectionMessage::GetType::s_guard | 1;
        UpdateLanguageSelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&UpdateLanguageSelectionMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x0061BBB0_GUI_GUILogin_RegisterHandler_AcceptTOSMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, AcceptTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061BBB0;
template <> inline Handler_0x0061BBB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const AcceptTOSMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_AcceptTOSMessage);
}

// FUNCTION: 0x0061BBB0
void GUI::GUILogin::RegisterHandler_AcceptTOSMessage()
{
    Handler_0x0061BBB0* h = new Handler_0x0061BBB0();
    if ((AcceptTOSMessage::GetType::s_guard & 1) == 0) {
        AcceptTOSMessage::GetType::s_guard = AcceptTOSMessage::GetType::s_guard | 1;
        AcceptTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&AcceptTOSMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061BC30_GUI_GUILogin_RegisterHandler_HandleOptionChangesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, HandleOptionChangesMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061BC30;
template <> inline Handler_0x0061BC30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const HandleOptionChangesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_HandleOptionChangesMessage);
}

// FUNCTION: 0x0061BC30
void GUI::GUILogin::RegisterHandler_HandleOptionChangesMessage()
{
    Handler_0x0061BC30* h = new Handler_0x0061BC30();
    if ((HandleOptionChangesMessage::GetType::s_guard & 1) == 0) {
        HandleOptionChangesMessage::GetType::s_guard = HandleOptionChangesMessage::GetType::s_guard | 1;
        HandleOptionChangesMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&HandleOptionChangesMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061BCB0_GUI_GUILogin_RegisterHandler_SetForwardingIdMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061BCB0;
template <> inline Handler_0x0061BCB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const SetForwardingIdMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_SetForwardingIdMessage);
}

// FUNCTION: 0x0061BCB0
void GUI::GUILogin::RegisterHandler_SetForwardingIdMessage()
{
    Handler_0x0061BCB0* h = new Handler_0x0061BCB0();
    if ((SetForwardingIdMessage::GetType::s_guard & 1) == 0) {
        SetForwardingIdMessage::GetType::s_guard = SetForwardingIdMessage::GetType::s_guard | 1;
        SetForwardingIdMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&SetForwardingIdMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061C090_GUI_GUILogin_RegisterHandler_DoCreateAccountMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCreateAccountMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061C090;
template <> inline Handler_0x0061C090::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoCreateAccountMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoCreateAccountMessage);
}

// FUNCTION: 0x0061C090
void GUI::GUILogin::RegisterHandler_DoCreateAccountMessage()
{
    Handler_0x0061C090* h = new Handler_0x0061C090();
    if ((DoCreateAccountMessage::GetType::s_guard & 1) == 0) {
        DoCreateAccountMessage::GetType::s_guard = DoCreateAccountMessage::GetType::s_guard | 1;
        DoCreateAccountMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&DoCreateAccountMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061E3F0_GUI_GUILogin_RegisterHandler_CancelAccountCreationMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelAccountCreationMessage,
    &GUI::GUILogin::HandleMessage>
    Handler_0x0061E3F0;
template <> inline Handler_0x0061E3F0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const CancelAccountCreationMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_CancelAccountCreationMessage);
}

// FUNCTION: 0x0061E3F0
void GUI::GUILogin::RegisterHandler_CancelAccountCreationMessage()
{
    Handler_0x0061E3F0* h = new Handler_0x0061E3F0();
    if ((CancelAccountCreationMessage::GetType::s_guard & 1) == 0) {
        CancelAccountCreationMessage::GetType::s_guard = CancelAccountCreationMessage::GetType::s_guard | 1;
        CancelAccountCreationMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&CancelAccountCreationMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x0061E470_GUI_GUILogin_RegisterHandler_ViewTOSMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ViewTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061E470;
template <> inline Handler_0x0061E470::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const ViewTOSMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_ViewTOSMessage);
}

// FUNCTION: 0x0061E470
void GUI::GUILogin::RegisterHandler_ViewTOSMessage()
{
    Handler_0x0061E470* h = new Handler_0x0061E470();
    if ((ViewTOSMessage::GetType::s_guard & 1) == 0) {
        ViewTOSMessage::GetType::s_guard = ViewTOSMessage::GetType::s_guard | 1;
        ViewTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ViewTOSMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061E4F0_GUI_GUILogin_RegisterHandler_CancelTOSMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061E4F0;
template <> inline Handler_0x0061E4F0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const CancelTOSMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_CancelTOSMessage);
}

// FUNCTION: 0x0061E4F0
void GUI::GUILogin::RegisterHandler_CancelTOSMessage()
{
    Handler_0x0061E4F0* h = new Handler_0x0061E4F0();
    if ((CancelTOSMessage::GetType::s_guard & 1) == 0) {
        CancelTOSMessage::GetType::s_guard = CancelTOSMessage::GetType::s_guard | 1;
        CancelTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&CancelTOSMessage::s_classInfo, (unsigned int)h);
}
