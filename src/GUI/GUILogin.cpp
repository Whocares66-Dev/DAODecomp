#include "GUI/GUILogin.h"
#include "GUI/DialogBoxClosedMessage.h"  // verified class header (tools/adopt.py)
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
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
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

#undef GetClassInfo
#undef RegisterClass
#define INHERITED_SLOT(method, args) method args; static const int method##PureSpecifier
#define HasMember(id) INHERITED_SLOT(HasMember, (id))
#define GetMemberId(name) INHERITED_SLOT(GetMemberId, (name))
#undef GetMemberId
#undef HasMember
#undef INHERITED_SLOT

namespace Messages {
bool Send(void* param_1, void* param_2);
}

template<> void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type count);

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLoginMessage, &GUI::GUILogin::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const DoLoginMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLoginMessage);
}

class GUIISOEntry;

namespace SmartData {
class Observable {
public:
    virtual ~Observable();
    int pad[2];
};
}

namespace GUI {
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrString;
}

namespace GUI {
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
}

namespace GUI {
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
}

namespace GUI {
typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrDyn;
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
void GUI::GUILogin::SetTOSText(void* text) {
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
        DoLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DoLoginMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0061C760_GUI_GUILogin_GUILogin.cpp
// FUNCTION: 0x0061C760
GUI::GUILogin::~GUILogin() {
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
