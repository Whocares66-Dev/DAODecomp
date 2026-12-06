// The original translation unit of the object 0x006191A0..0x0061FBA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ErrorResultMessage.h"
#include "SetForwardingIdMessage.h"

Messages::ClassInfo ErrorResultMessage::s_classInfo = {-1, 0};

unsigned int ErrorResultMessage::GetType::s_guard;

#include "GUI/GUILogin.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "CClientExoApp.h"
#include "GUTF8Util.h"
#include "MessageRegistry.h"
#include "DoLoginMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "DoLogoutMessage.h"
#include "DoCancelLoginMessage.h"
#include "BeginAccountCreationFlowMessage.h"
#include "UpdateCountrySelectionMessage.h"
#include "UpdateLanguageSelectionMessage.h"
#include "AcceptTOSMessage.h"
#include "HandleOptionChangesMessage.h"
#include "DoCreateAccountMessage.h"
#include "CancelAccountCreationMessage.h"
#include "ViewTOSMessage.h"
#include "CancelTOSMessage.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "BuyDownloadMessage.h"
#include "PopupData.h"
#include "GameModeController.h"
#include "Eclipse/IGraphicsInternal.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#undef GetClassInfo
#undef RegisterClass

template __declspec(noinline) void std::basic_string<wchar_t, std::char_traits<wchar_t>,
                                                     ECMemory::StringAllocator<wchar_t> >::resize(size_type count);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLoginMessage, &GUI::GUILogin::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_DoLoginMessage);
}

extern CClientOptions *g_ClientOptions;

extern CClientExoApp *g_clientExoApp;

extern Eclipse::IGraphicsInternal *g_graphics;

// VC8 can see the integer attribute constructor here and still calls it out of line.
template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &initialValue) throw()
    : InternalStorage<int>(initialValue)
{
}

Messages::ClassInfo GUI::GUILogin::s_classInfo = {-1, 0};

Messages::ClassInfo DoLoginMessage::s_classInfo = {-1, 0};

unsigned int DoLoginMessage::GetType::s_guard;

void FUN_00AD6940();

Messages::ClassInfo DoLogoutMessage::s_classInfo = {-1, 0};

unsigned int DoLogoutMessage::GetType::s_guard;

Messages::ClassInfo DoCancelLoginMessage::s_classInfo = {-1, 0};

unsigned int DoCancelLoginMessage::GetType::s_guard;

Messages::ClassInfo BeginAccountCreationFlowMessage::s_classInfo = {-1, 0};

unsigned int BeginAccountCreationFlowMessage::GetType::s_guard;

Messages::ClassInfo DoCreateAccountMessage::s_classInfo = {-1, 0};

unsigned int DoCreateAccountMessage::GetType::s_guard;

Messages::ClassInfo CancelAccountCreationMessage::s_classInfo = {-1, 0};

unsigned int CancelAccountCreationMessage::GetType::s_guard;

Messages::ClassInfo ViewTOSMessage::s_classInfo = {-1, 0};

unsigned int ViewTOSMessage::GetType::s_guard;

Messages::ClassInfo CancelTOSMessage::s_classInfo = {-1, 0};

unsigned int CancelTOSMessage::GetType::s_guard;

Messages::ClassInfo AcceptTOSMessage::s_classInfo = {-1, 0};

unsigned int AcceptTOSMessage::GetType::s_guard;

Messages::ClassInfo UpdateCountrySelectionMessage::s_classInfo = {-1, 0};

unsigned int UpdateCountrySelectionMessage::GetType::s_guard;

Messages::ClassInfo UpdateLanguageSelectionMessage::s_classInfo = {-1, 0};

unsigned int UpdateLanguageSelectionMessage::GetType::s_guard;

Messages::ClassInfo HandleOptionChangesMessage::s_classInfo = {-1, 0};

unsigned int HandleOptionChangesMessage::GetType::s_guard;

Messages::ClassInfo SetForwardingIdMessage::s_classInfo = {-1, 0};

unsigned int SetForwardingIdMessage::GetType::s_guard;

// From src/Messaging/0x006191A0_ErrorResultMessage_ErrorResultMessage.cpp
// FUNCTION: 0x006191A0
ErrorResultMessage::ErrorResultMessage() : errorCode(0)
{
}

// From
// src/Messaging/0x00619200_ErrorResultMessage_ErrorResultMessage_constErrorResultMessage.cpp
// FUNCTION: 0x00619200
ErrorResultMessage::ErrorResultMessage(const ErrorResultMessage &other)
    : Messages::Message(other), errorCode(other.errorCode), text(other.text)
{
}

// From
// src/Messaging/0x00619270_SetForwardingIdMessage_SetForwardingIdMessage.cpp
// FUNCTION: 0x00619270
SetForwardingIdMessage::SetForwardingIdMessage() : Messages::Message()
{
}

// From
// src/Messaging/0x006192D0_SetForwardingIdMessage_SetForwardingIdMessage_constSetForwardingIdMessage.cpp
// FUNCTION: 0x006192D0
SetForwardingIdMessage::SetForwardingIdMessage(const SetForwardingIdMessage &other)
    : Messages::Message(other), name(other.name)
{
}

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

// From src/Messaging/0x00619550_DoLoginMessage_Create.cpp
// FUNCTION: 0x00619550
void *__cdecl DoLoginMessage::Create()
{
    return new DoLoginMessage();
}

// From src/Messaging/0x006195B0_DoLogoutMessage_Create.cpp
// FUNCTION: 0x006195B0
void *DoLogoutMessage::Create()
{
    return new DoLogoutMessage;
}

// From src/Messaging/0x00619610_DoCancelLoginMessage_Create.cpp
// FUNCTION: 0x00619610
void *__cdecl DoCancelLoginMessage::Create()
{
    return new DoCancelLoginMessage();
}

// From src/Messaging/0x00619670_ErrorResultMessage_Create.cpp
// FUNCTION: 0x00619670
void *ErrorResultMessage::Create()
{
    return new ErrorResultMessage();
}

// From src/Messaging/0x006196E0_BeginAccountCreationFlowMessage_Create.cpp
// FUNCTION: 0x006196E0
void *__cdecl BeginAccountCreationFlowMessage::Create()
{
    return new BeginAccountCreationFlowMessage();
}

// From src/Messaging/0x00619740_UpdateCountrySelectionMessage_Create.cpp
// FUNCTION: 0x00619740
void *UpdateCountrySelectionMessage::Create()
{
    return new UpdateCountrySelectionMessage();
}

// From src/Messaging/0x006197C0_UpdateLanguageSelectionMessage_Create.cpp
// FUNCTION: 0x006197C0
void *UpdateLanguageSelectionMessage::Create()
{
    return new UpdateLanguageSelectionMessage();
}

// From src/Messaging/0x00619840_DoCreateAccountMessage_Create.cpp
// FUNCTION: 0x00619840
Messages::Message *DoCreateAccountMessage::Create()
{
    return new DoCreateAccountMessage();
}

// From src/Messaging/0x006198A0_CancelAccountCreationMessage_Create.cpp
// FUNCTION: 0x006198A0
void *CancelAccountCreationMessage::Create()
{
    return new CancelAccountCreationMessage();
}

// From src/Messaging/0x00619900_ViewTOSMessage_Create.cpp
// FUNCTION: 0x00619900
void *__cdecl ViewTOSMessage::Create()
{
    return new ViewTOSMessage();
}

// From src/Messaging/0x00619960_CancelTOSMessage_Create.cpp
// FUNCTION: 0x00619960
void *CancelTOSMessage::Create()
{
    return new CancelTOSMessage();
}

// From src/Messaging/0x006199C0_AcceptTOSMessage_Create.cpp
// FUNCTION: 0x006199C0
void *AcceptTOSMessage::Create()
{
    return new AcceptTOSMessage();
}

// From src/Messaging/0x00619A20_HandleOptionChangesMessage_Create.cpp
// FUNCTION: 0x00619A20
Messages::Message *HandleOptionChangesMessage::Create()
{
    return new HandleOptionChangesMessage();
}

// From src/Messaging/0x00619A80_SetForwardingIdMessage_Create.cpp
// FUNCTION: 0x00619A80
void *SetForwardingIdMessage::Create()
{
    return new SetForwardingIdMessage();
}

// The class info itself: the scenes' own class infos call it with no this set
// up.
// FUNCTION: 0x00619AF0
inline __declspec(noinline) Messages::ClassInfo *GUI::GUIScene::GetClassInfo(...)
{
    return StaticClassInfo();
}

// From src/Messaging/0x00619B50_DoLoginMessage_GetType.cpp
// FUNCTION: 0x00619B50
void *DoLoginMessage::GetType()
{
    if ((DoLoginMessage::GetType::s_guard & 1) == 0)
    {
        DoLoginMessage::GetType::s_guard = DoLoginMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619B80_DoLoginMessage_Clone.cpp
// FUNCTION: 0x00619B80
void *DoLoginMessage::Clone()
{
    return new DoLoginMessage(*this);
}

// From src/Messaging/0x00619BF0_DoLoginMessage_InitType.cpp
// FUNCTION: 0x00619BF0
void DoLoginMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00619C10_DoLoginMessage_GetName.cpp
// FUNCTION: 0x00619C10
void *DoLoginMessage::GetName()
{
    static ECBase::ECString s_name(L"DoLoginMessage");
    return &s_name;
}

// From src/Messaging/0x00619C80_DoLogoutMessage_GetType.cpp
// FUNCTION: 0x00619C80
void *DoLogoutMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619CB0_DoLogoutMessage_Clone.cpp
// FUNCTION: 0x00619CB0
void *DoLogoutMessage::Clone()
{
    DoLogoutMessage *p = new DoLogoutMessage(*this);
    return p;
}

// From src/Messaging/0x00619D20_DoLogoutMessage_InitType.cpp
// FUNCTION: 0x00619D20
void DoLogoutMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00619D40_DoLogoutMessage_GetName.cpp
// FUNCTION: 0x00619D40
void *DoLogoutMessage::GetName()
{
    static ECBase::ECString s_name(L"DoLogoutMessage");
    return &s_name;
}

// From src/Messaging/0x00619DB0_DoCancelLoginMessage_GetType.cpp
// FUNCTION: 0x00619DB0
void *DoCancelLoginMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619DE0_DoCancelLoginMessage_Clone.cpp
// FUNCTION: 0x00619DE0
void *DoCancelLoginMessage::Clone()
{
    return new DoCancelLoginMessage(*this);
}

// From src/Messaging/0x00619E50_DoCancelLoginMessage_InitType.cpp
// FUNCTION: 0x00619E50
void DoCancelLoginMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00619E70_DoCancelLoginMessage_GetName.cpp
// FUNCTION: 0x00619E70
void *DoCancelLoginMessage::GetName()
{
    static ECBase::ECString s_name(L"DoCancelLoginMessage");
    return &s_name;
}

// From src/Messaging/0x00619EE0_BeginAccountCreationFlowMessage_GetType.cpp
// FUNCTION: 0x00619EE0
void *BeginAccountCreationFlowMessage::GetType()
{
    if ((BeginAccountCreationFlowMessage::GetType::s_guard & 1) == 0)
    {
        BeginAccountCreationFlowMessage::GetType::s_guard = BeginAccountCreationFlowMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619F10_BeginAccountCreationFlowMessage_Clone.cpp
// FUNCTION: 0x00619F10
void *BeginAccountCreationFlowMessage::Clone()
{
    return new BeginAccountCreationFlowMessage(*this);
}

// From src/Messaging/0x00619F80_BeginAccountCreationFlowMessage_InitType.cpp
// FUNCTION: 0x00619F80
void BeginAccountCreationFlowMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00619FA0_BeginAccountCreationFlowMessage_GetName.cpp
// FUNCTION: 0x00619FA0
void *BeginAccountCreationFlowMessage::GetName()
{
    static ECBase::ECString s_name(L"BeginAccountCreationFlowMessage");
    return &s_name;
}

// From src/Messaging/0x0061A010_DoCreateAccountMessage_GetType.cpp
// FUNCTION: 0x0061A010
void *DoCreateAccountMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A040_DoCreateAccountMessage_Clone.cpp
// FUNCTION: 0x0061A040
void *DoCreateAccountMessage::Clone()
{
    return new DoCreateAccountMessage(*this);
}

// From src/Messaging/0x0061A0B0_DoCreateAccountMessage_InitType.cpp
// FUNCTION: 0x0061A0B0
void DoCreateAccountMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A0D0_DoCreateAccountMessage_GetName.cpp
// FUNCTION: 0x0061A0D0
void *DoCreateAccountMessage::GetName()
{
    static ECBase::ECString s_name(L"DoCreateAccountMessage");
    return &s_name;
}

// From src/Messaging/0x0061A140_CancelAccountCreationMessage_GetType.cpp
// FUNCTION: 0x0061A140
void *CancelAccountCreationMessage::GetType()
{
    if ((CancelAccountCreationMessage::GetType::s_guard & 1) == 0)
    {
        CancelAccountCreationMessage::GetType::s_guard = CancelAccountCreationMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A170_CancelAccountCreationMessage_Clone.cpp
// FUNCTION: 0x0061A170
void *CancelAccountCreationMessage::Clone()
{
    return new CancelAccountCreationMessage(*this);
}

// From src/Messaging/0x0061A1E0_CancelAccountCreationMessage_InitType.cpp
// FUNCTION: 0x0061A1E0
void CancelAccountCreationMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A200_CancelAccountCreationMessage_GetName.cpp
// FUNCTION: 0x0061A200
void *CancelAccountCreationMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelAccountCreationMessage");
    return &s_name;
}

// From src/Messaging/0x0061A270_ViewTOSMessage_GetType.cpp
// FUNCTION: 0x0061A270
void *ViewTOSMessage::GetType()
{
    if ((ViewTOSMessage::GetType::s_guard & 1) == 0)
    {
        ViewTOSMessage::GetType::s_guard = ViewTOSMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A2A0_ViewTOSMessage_Clone.cpp
// FUNCTION: 0x0061A2A0
void *ViewTOSMessage::Clone()
{
    return new ViewTOSMessage(*this);
}

// From src/Messaging/0x0061A310_ViewTOSMessage_InitType.cpp
// FUNCTION: 0x0061A310
void ViewTOSMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A330_ViewTOSMessage_GetName.cpp
// FUNCTION: 0x0061A330
void *ViewTOSMessage::GetName()
{
    static ECBase::ECString s_name(L"ViewTOSMessage");
    return &s_name;
}

// From src/Messaging/0x0061A3A0_CancelTOSMessage_GetType.cpp
// FUNCTION: 0x0061A3A0
void *CancelTOSMessage::GetType()
{
    if ((CancelTOSMessage::GetType::s_guard & 1) == 0)
    {
        CancelTOSMessage::GetType::s_guard = CancelTOSMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A3D0_CancelTOSMessage_Clone.cpp
// FUNCTION: 0x0061A3D0
void *CancelTOSMessage::Clone()
{
    return new CancelTOSMessage(*this);
}

// From src/Messaging/0x0061A440_CancelTOSMessage_InitType.cpp
// FUNCTION: 0x0061A440
void CancelTOSMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A460_CancelTOSMessage_GetName.cpp
// FUNCTION: 0x0061A460
void *CancelTOSMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelTOSMessage");
    return &s_name;
}

// From src/Messaging/0x0061A4D0_AcceptTOSMessage_GetType.cpp
// FUNCTION: 0x0061A4D0
void *AcceptTOSMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A500_AcceptTOSMessage_Clone.cpp
// FUNCTION: 0x0061A500
void *AcceptTOSMessage::Clone()
{
    return new AcceptTOSMessage(*this);
}

// From src/Messaging/0x0061A570_AcceptTOSMessage_InitType.cpp
// FUNCTION: 0x0061A570
void AcceptTOSMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A590_AcceptTOSMessage_GetName.cpp
// FUNCTION: 0x0061A590
void *AcceptTOSMessage::GetName()
{
    static ECBase::ECString s_name(L"AcceptTOSMessage");
    return &s_name;
}

// From src/Messaging/0x0061A600_UpdateCountrySelectionMessage_GetType.cpp
// FUNCTION: 0x0061A600
void *UpdateCountrySelectionMessage::GetType()
{
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0)
    {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A630_UpdateCountrySelectionMessage_Clone.cpp
// FUNCTION: 0x0061A630
void *UpdateCountrySelectionMessage::Clone()
{
    return new UpdateCountrySelectionMessage(*this);
}

// From src/Messaging/0x0061A6A0_UpdateCountrySelectionMessage_InitType.cpp
// FUNCTION: 0x0061A6A0
void UpdateCountrySelectionMessage::InitType()
{
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0)
    {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A6C0_UpdateCountrySelectionMessage_GetName.cpp
// FUNCTION: 0x0061A6C0
void *UpdateCountrySelectionMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateCountrySelectionMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void UpdateCountrySelectionMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&countryIndex);
}

// From src/Messaging/0x0061A730_UpdateLanguageSelectionMessage_GetType.cpp
// FUNCTION: 0x0061A730
void *UpdateLanguageSelectionMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A760_UpdateLanguageSelectionMessage_Clone.cpp
// FUNCTION: 0x0061A760
void *UpdateLanguageSelectionMessage::Clone()
{
    return new UpdateLanguageSelectionMessage(*this);
}

// From src/Messaging/0x0061A7D0_UpdateLanguageSelectionMessage_InitType.cpp
// FUNCTION: 0x0061A7D0
void UpdateLanguageSelectionMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A7F0_UpdateLanguageSelectionMessage_GetName.cpp
// FUNCTION: 0x0061A7F0
void *UpdateLanguageSelectionMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateLanguageSelectionMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void UpdateLanguageSelectionMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&languageIndex);
}

// From src/Messaging/0x0061A860_ErrorResultMessage_GetType.cpp
// FUNCTION: 0x0061A860
void *ErrorResultMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A890_ErrorResultMessage_Clone.cpp
// FUNCTION: 0x0061A890
void *ErrorResultMessage::Clone()
{
    return new ErrorResultMessage(*this);
}

// From src/Messaging/0x0061A900_ErrorResultMessage_InitType.cpp
// FUNCTION: 0x0061A900
void ErrorResultMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x0061A920
void ErrorResultMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&errorCode);
    input->ReadString(&text);
}

// From src/Messaging/0x0061A950_ErrorResultMessage_GetName.cpp
// FUNCTION: 0x0061A950
void *ErrorResultMessage::GetName()
{
    static ECBase::ECString s_name(L"ErrorResultMessage");
    return &s_name;
}

// From src/Messaging/0x0061A9C0_HandleOptionChangesMessage_GetType.cpp
// FUNCTION: 0x0061A9C0
void *HandleOptionChangesMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A9F0_HandleOptionChangesMessage_Clone.cpp
// FUNCTION: 0x0061A9F0
void *HandleOptionChangesMessage::Clone()
{
    return new HandleOptionChangesMessage(*this);
}

// From src/Messaging/0x0061AA60_HandleOptionChangesMessage_InitType.cpp
// FUNCTION: 0x0061AA60
void HandleOptionChangesMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061AA80_HandleOptionChangesMessage_GetName.cpp
// FUNCTION: 0x0061AA80
void *HandleOptionChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"HandleOptionChangesMessage");
    return &s_name;
}

// From src/Messaging/0x0061AAF0_SetForwardingIdMessage_GetType.cpp
// FUNCTION: 0x0061AAF0
void *SetForwardingIdMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061AB20_SetForwardingIdMessage_Clone.cpp
// FUNCTION: 0x0061AB20
void *SetForwardingIdMessage::Clone()
{
    return new SetForwardingIdMessage(*this);
}

// From src/Messaging/0x0061AB90_SetForwardingIdMessage_InitType.cpp
// FUNCTION: 0x0061AB90
void SetForwardingIdMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061ABB0_SetForwardingIdMessage_GetName.cpp
// FUNCTION: 0x0061ABB0
void *SetForwardingIdMessage::GetName()
{
    static ECBase::ECString s_name(L"SetForwardingIdMessage");
    return &s_name;
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void SetForwardingIdMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

// FUNCTION: 0x0061AC20
void GUI::GUILogin::Close()
{
    GUIScene::Close();
    if (!s2e0.GetValueAddress()->empty())
    {
        if (EclipseGame::Get() != 0)
        {
            if (EclipseGame::Get()->GetOnlineFeatures()->storeAvailable != 0)
            {
                EclipseGame *game = EclipseGame::Get();
                PRCGUIShared *target = game->GetOnlineFeatures()->prcGuiShared;
                if (target != 0)
                {
                    BuyDownloadMessage message;
                    message.name = *s2e0.Get();
                    Messages::Send(&message, target);
                }
            }
        }
        if (!flag308)
        {
            s2e0.Set(L"");
        }
    }
}

// FUNCTION: 0x0061AD40
bool GUI::GUILogin::HandleMessage_DoLoginMessage(void *message)
{
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0)
    {
        char tag[16];
        g_clientExoApp->guiSystem->ShowScene(0x31);
        tag[0] = 0;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        ECBase::ECString tmp(*s110.GetValueAddress());
        features->strA = tmp;
        features->accountName.Set(features->strA);
        tmp = *s138.GetValueAddress();
        features->str6BB0 = tmp;
        features->Login();
    }
    return true;
}

// FUNCTION: 0x0061AE50
bool GUI::GUILogin::HandleMessage_DoLogoutMessage(void *message)
{
    EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
    s138.Set(L"");
    s160.Set(L"");
    sE8.Set(*LocString(0x5c60f).GetText());
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->RefreshEntitlements();
        ContentManager *cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        if (cm != 0)
        {
            cm->MarkStatusDirty();
            cm->Refresh(0, 1);
        }
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
        EclipseGame::Get()->GetOnlineFeatures()->addInChangesPending = 1;
    }
    return true;
}

// FUNCTION: 0x0061AFD0
bool GUI::GUILogin::HandleMessage_HandleOptionChangesMessage(void *message)
{
    if (g_ClientOptions->attr250.Get())
    {
        if (EclipseGame::Get()->GetOnlineFeatures()->isConnected == 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->BeginConnect();
        }
    }
    if (!g_ClientOptions->attr250.Get())
    {
        if (EclipseGame::Get()->GetOnlineFeatures()->isConnected != 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->Disconnect();
        }
    }
    return true;
}

// From src/GUI/0x0061B050_GUI_GUILogin_HandleMessage_DoCancelLoginMessage.cpp
// FUNCTION: 0x0061B050
bool GUI::GUILogin::HandleMessage_DoCancelLoginMessage(void *message)
{
    if (!flag308)
    {
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
    }
    else
    {
        EclipseGame::Get()->GetOnlineFeatures()->CancelLogin();
        flag309 = false;
    }
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            gs->CloseScene(0x31);
        }
    }
    OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
    if (f->prcRebootFlag != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
    }
    return true;
}

// FUNCTION: 0x0061B0E0
bool GUI::GUILogin::HandleMessage_ErrorResultMessage(const ::ErrorResultMessage &messageRef)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            DialogBoxClosedMessage msg;
            Messages::Send(&msg, gui);
        }
    }
    return true;
}

// FUNCTION: 0x0061B170
bool GUI::GUILogin::HandleMessage_AcceptTOSMessage(void *message)
{
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        b258.Set(true);
        b268.Set(true);
        gui->HideAndUnstack(0x35);
        if (!flag308)
        {
            EclipseGame::Get()->GetOnlineFeatures()->AcceptTermsOfService(true);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0061B1F0
GUIISOEntry::~GUIISOEntry()
{
}

// FUNCTION: 0x0061B2B0
void GUI::GUILogin::OnShow()
{
    ECBase::ECString name;
    if (EclipseGame::Get() != 0)
    {
        if (sE8.GetValueAddress()->empty() || EclipseGame::Get()->GetOnlineFeatures()->isLoggedIn == 0)
        {
            sE8.Set(*LocString(0x5c60f).GetText());
        }
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (!features->strA.empty())
        {
            name = EclipseGame::Get()->GetOnlineFeatures()->strA;
            if (EclipseGame::Get()->GetOnlineFeatures()->isLoggedIn != 0)
            {
                s138.Set(L"********");
            }
            else
            {
                s138.Set(L"");
                s160.Set(L"");
                EclipseGame::Get()->GetOnlineFeatures()->ClearSavedLogin();
            }
        }
        else
        {
            name = EclipseGame::Get()->GetOnlineFeatures()->strA;
        }
        b210.Set(true);
    }
    s110.Set(name);
    GUI::GUIScene::OnShow();
}

// FUNCTION: 0x0061B4E0
bool GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage(void *message)
{
    int index = static_cast< ::UpdateCountrySelectionMessage *>(message)->countryIndex;
    if (i1e0.Get() != index)
    {
        i1e0.Set(index);
        const ECBase::ECString &name = *(*d2a8.GetValueAddress())[i1e0.Get()]->name.GetValueAddress();
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        features->str6C20 = name;
        b258.Set(false);
        b268.Set(false);
    }
    return true;
}

// FUNCTION: 0x0061B590
bool GUI::GUILogin::StoreAccountCreationDetails()
{
    if (EclipseGame::Get() != 0)
    {
        int countryIndex = i1e0.Get();
        GUIISOEntry *country = (*d2a8.GetValueAddress())[countryIndex];
        int languageIndex = i1f0.Get();
        GUIISOEntry *language = (*d2c4.GetValueAddress())[languageIndex];
        bool flag = b210.Get();
        EclipseGame::Get()->GetOnlineFeatures()->subscribeToNewsletter = flag;
        EclipseGame::Get()->GetOnlineFeatures()->CreateAccount(
            *s110.GetValueAddress(), *s138.GetValueAddress(), i198.Get(), i188.Get(), i1a8.Get(),
            *country->name.GetValueAddress(), *language->name.GetValueAddress(), b220.Get(), 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x0061B760
void GUI::GUILogin::SetTOSText(void *text)
{
    int len = GUTF8Util::GetLength((const char *)text, -1);
    ECBase::ECString s;
    s.resize(len);
    GUTF8Util::DecodeString((wchar_t *)s.c_str(), (const char *)text, -1);
    s230.Set(s);
    b278.Set(true);
}

// FUNCTION: 0x0061B830
void GUI::GUILogin::RegisterHandler_DoLoginMessage()
{
    Handler *h = new Handler();
    if ((DoLoginMessage::GetType::s_guard & 1) == 0)
    {
        DoLoginMessage::GetType::s_guard = DoLoginMessage::GetType::s_guard | 1;
        DoLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &DoLoginMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLogoutMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061B8B0;

template <> inline Handler_0x0061B8B0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_DoLogoutMessage);
}

// FUNCTION: 0x0061B8B0
void GUI::GUILogin::RegisterHandler_DoLogoutMessage()
{
    Handler_0x0061B8B0 *h = new Handler_0x0061B8B0();
    if ((DoLogoutMessage::GetType::s_guard & 1) == 0)
    {
        DoLogoutMessage::GetType::s_guard = DoLogoutMessage::GetType::s_guard | 1;
        DoLogoutMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &DoLogoutMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCancelLoginMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061B930;

template <> inline Handler_0x0061B930::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_DoCancelLoginMessage);
}

// FUNCTION: 0x0061B930
void GUI::GUILogin::RegisterHandler_DoCancelLoginMessage()
{
    Handler_0x0061B930 *h = new Handler_0x0061B930();
    if ((DoCancelLoginMessage::GetType::s_guard & 1) == 0)
    {
        DoCancelLoginMessage::GetType::s_guard = DoCancelLoginMessage::GetType::s_guard | 1;
        DoCancelLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &DoCancelLoginMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ErrorResultMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061B9B0;

template <> inline Handler_0x0061B9B0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_ErrorResultMessage);
}

// FUNCTION: 0x0061B9B0
void GUI::GUILogin::RegisterHandler_ErrorResultMessage()
{
    Handler_0x0061B9B0 *h = new Handler_0x0061B9B0();
    if ((ErrorResultMessage::GetType::s_guard & 1) == 0)
    {
        ErrorResultMessage::GetType::s_guard = ErrorResultMessage::GetType::s_guard | 1;
        ErrorResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ErrorResultMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, BeginAccountCreationFlowMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BA30;

template <> inline Handler_0x0061BA30::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage);
}

// FUNCTION: 0x0061BA30
void GUI::GUILogin::RegisterHandler_BeginAccountCreationFlowMessage()
{
    Handler_0x0061BA30 *h = new Handler_0x0061BA30();
    if ((BeginAccountCreationFlowMessage::GetType::s_guard & 1) == 0)
    {
        BeginAccountCreationFlowMessage::GetType::s_guard = BeginAccountCreationFlowMessage::GetType::s_guard | 1;
        BeginAccountCreationFlowMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &BeginAccountCreationFlowMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateCountrySelectionMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BAB0;

template <> inline Handler_0x0061BAB0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage);
}

// FUNCTION: 0x0061BAB0
void GUI::GUILogin::RegisterHandler_UpdateCountrySelectionMessage()
{
    Handler_0x0061BAB0 *h = new Handler_0x0061BAB0();
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0)
    {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        UpdateCountrySelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &UpdateCountrySelectionMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateLanguageSelectionMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BB30;

template <> inline Handler_0x0061BB30::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage);
}

// FUNCTION: 0x0061BB30
void GUI::GUILogin::RegisterHandler_UpdateLanguageSelectionMessage()
{
    Handler_0x0061BB30 *h = new Handler_0x0061BB30();
    if ((UpdateLanguageSelectionMessage::GetType::s_guard & 1) == 0)
    {
        UpdateLanguageSelectionMessage::GetType::s_guard = UpdateLanguageSelectionMessage::GetType::s_guard | 1;
        UpdateLanguageSelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &UpdateLanguageSelectionMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, AcceptTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061BBB0;

template <> inline Handler_0x0061BBB0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_AcceptTOSMessage);
}

// FUNCTION: 0x0061BBB0
void GUI::GUILogin::RegisterHandler_AcceptTOSMessage()
{
    Handler_0x0061BBB0 *h = new Handler_0x0061BBB0();
    if ((AcceptTOSMessage::GetType::s_guard & 1) == 0)
    {
        AcceptTOSMessage::GetType::s_guard = AcceptTOSMessage::GetType::s_guard | 1;
        AcceptTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &AcceptTOSMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, HandleOptionChangesMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BC30;

template <> inline Handler_0x0061BC30::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_HandleOptionChangesMessage);
}

// FUNCTION: 0x0061BC30
void GUI::GUILogin::RegisterHandler_HandleOptionChangesMessage()
{
    Handler_0x0061BC30 *h = new Handler_0x0061BC30();
    if ((HandleOptionChangesMessage::GetType::s_guard & 1) == 0)
    {
        HandleOptionChangesMessage::GetType::s_guard = HandleOptionChangesMessage::GetType::s_guard | 1;
        HandleOptionChangesMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &HandleOptionChangesMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BCB0;

template <> inline Handler_0x0061BCB0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_SetForwardingIdMessage);
}

// FUNCTION: 0x0061BCB0
void GUI::GUILogin::RegisterHandler_SetForwardingIdMessage()
{
    Handler_0x0061BCB0 *h = new Handler_0x0061BCB0();
    if ((SetForwardingIdMessage::GetType::s_guard & 1) == 0)
    {
        SetForwardingIdMessage::GetType::s_guard = SetForwardingIdMessage::GetType::s_guard | 1;
        SetForwardingIdMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SetForwardingIdMessage::s_classInfo, h);
}

// FUNCTION: 0x0061BD50
GUIISOEntry::GUIISOEntry(void *isoCode, void *displayName) : name(ECBase::ECString()), m80(ECBase::ECString())
{
    AddNamedMember(L"ISOCode", &name);
    AddNamedMember(L"Name", &m80);
    name.Set(*static_cast<const ECBase::ECString *>(isoCode));
    m80.Set(*static_cast<const ECBase::ECString *>(displayName));
}

// FUNCTION: 0x0061BF10
bool GUI::GUILogin::HandleMessage_DoCreateAccountMessage(void *message)
{
    if (b258.Get() && b268.Get())
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->accountCreationAvailable != 0)
        {
            if (!flag309)
            {
                EclipseGame::Get()->GetOnlineFeatures()->AcceptTermsOfService(b258.Get());
                flag309 = true;
            }
            else
            {
                return StoreAccountCreationDetails();
            }
        }
        return true;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        PopupData popup;
        popup.first.AssignText(*LocString(0x5b68a).GetText());
        *(unsigned char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUILogin.ErrorResult");
        gui->ShowPopup(&popup);
    }
    return false;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCreateAccountMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061C090;

template <> inline Handler_0x0061C090::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_DoCreateAccountMessage);
}

// FUNCTION: 0x0061C090
void GUI::GUILogin::RegisterHandler_DoCreateAccountMessage()
{
    Handler_0x0061C090 *h = new Handler_0x0061C090();
    if ((DoCreateAccountMessage::GetType::s_guard & 1) == 0)
    {
        DoCreateAccountMessage::GetType::s_guard = DoCreateAccountMessage::GetType::s_guard | 1;
        DoCreateAccountMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &DoCreateAccountMessage::s_classInfo, h);
}

// FUNCTION: 0x0061C2C0
void GUI::GUILogin::SelectDefaultCountry()
{
    i200.Set(0);
    ECBase::ECDynArray<GUIISOEntry *> languages(*d2c4.GetValueAddress());
    ECBase::ECString setting(*g_ClientOptions->attr118.GetValueAddress());
    ECBase::ECString code = setting.ToUpperAscii().CheckedSubstring(0, 2);
    int count = languages.InlineSize();
    for (unsigned int i = 0; (int)i < count; ++i)
    {
        if (languages[i]->name.GetValueAddress()->operator==(code))
        {
            i200.Set(i);
            break;
        }
    }
}

// FUNCTION: 0x0061C4C0
void GUI::GUILogin::ClearCountryList()
{
    d2a8.GetValueAddress()->DestroyAll(0);
    d2a8.NotifyObservers();
}

// FUNCTION: 0x0061C4F0
void GUI::GUILogin::ClearLanguageList()
{
    d2c4.GetValueAddress()->DestroyAll(0);
    d2c4.NotifyObservers();
}

// FUNCTION: 0x0061C520
void GUI::GUILogin::AddCountryEntry(const char *code, const char *name, bool select)
{
    ECBase::ECString wideName;
    ECBase::ECString wideCode(code);
    wideName.resize(GUTF8Util::GetLength(name, -1));
    GUTF8Util::DecodeString((wchar_t *)wideName.c_str(), name, -1);
    GUIISOEntry *entry = new GUIISOEntry(&wideCode, &wideName);
    ECBase::ECDynArray<GUIISOEntry *> *list = d2a8.GetValueAddressForChange();
    list->push_back(entry);
    d2a8.NotifyObservers();
    if (select == true)
    {
        i1e0.Set(d2a8.GetValueAddress()->InlineSize() - 1);
    }
}

// FUNCTION: 0x0061C680
void GUI::GUILogin::AddLanguageEntry(const ECBase::ECString &isoCode, unsigned int stringRef)
{
    LocString text(stringRef);
    GUIISOEntry *entry = new GUIISOEntry((void *)&isoCode, text.GetText());
    ECBase::ECDynArray<GUIISOEntry *> *list = d2c4.GetValueAddress();
    list->push_back(entry);
    d2c4.NotifyObservers();
}

// FUNCTION: 0x0061C760
GUI::GUILogin::~GUILogin()
{
    ClearCountryList();
    ClearLanguageList();
}

// FUNCTION: 0x0061C980
inline Messages::ClassInfo *GUI::GUILogin::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0061C9B0
inline void GUI::GUIScene::RegisterClass()
{
    Messages::ClassInfo *info = static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
    if (info->id == -1)
    {
        SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0061C9D0
GUI::GUIScene::GUIScene(const GUIScene &other)
    : SmartData::SmartObject(other), name(other.name), filename(other.filename), layer(other.layer),
      behaviourMask(other.behaviourMask), movieFlags(other.movieFlags), cached(other.cached), system(other.system),
      shown(other.shown), hiddenKept(other.hiddenKept), field_0xBE(other.field_0xBE), field_0xBF(other.field_0xBF)
{
}

// FUNCTION: 0x0061CAE0
inline Messages::ClassInfo *GUI::GUIScene::GetClassInfo()
{
    return static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
}

// FUNCTION: 0x0061CAF0
SmartData::SmartObject *GUI::GUIScene::Clone()
{
    return new GUIScene(*this);
}

// FUNCTION: 0x0061CBE0
GUI::GUILogin::GUILogin(const GUILogin &other)
    : GUIScene(other), s0c0(other.s0c0), sE8(other.sE8), s110(other.s110), s138(other.s138), s160(other.s160),
      i188(other.i188), i198(other.i198), i1a8(other.i1a8), s1b8(other.s1b8), i1e0(other.i1e0), i1f0(other.i1f0),
      i200(other.i200), b210(other.b210), b220(other.b220), s230(other.s230), b258(other.b258), b268(other.b268),
      b278(other.b278), b288(other.b288), i298(other.i298), d2a8(other.d2a8), d2c4(other.d2c4), s2e0(other.s2e0)
{
    flag308 = other.flag308;
    flag309 = other.flag309;
    flag30a = other.flag30a;
}

// FUNCTION: 0x0061CE40
SmartData::SmartObject *GUI::GUILogin::Clone()
{
    return new GUILogin(*this);
}

// FUNCTION: 0x0061CEB0
bool GUI::GUILogin::HandleLoginState(int status)
{
    if (!g_clientExoApp)
    {
        return true;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (!gui)
    {
        return true;
    }
    switch (status)
    {
    case 1:
        if (!EclipseGame::Get()->GetOnlineFeatures()->prcRebootFlag)
        {
            gui->CloseScene(0x31);
        }
        if (!flag308)
        {
            gui->HideAndUnstack(0x27);
            s0c0.Set(*LocString(0x5b689).GetText());
            sE8.Set(*LocString(0x5faa1).GetText());
            i298.Set(0);
        }
        else
        {
            gui->HideAndUnstack(0x33);
            s0c0.Set(*LocString(0x5b689).GetText());
            sE8.Set(*LocString(0x5b68c).GetText());
            i298.Set(0);
            int scene = 0x27;
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            features->vec11C.push_back(scene);
        }
        flag308 = false;
        flag309 = false;
        b258.Set(false);
        b268.Set(false);
        break;
    case 5:
        if (!EclipseGame::Get())
        {
            break;
        }
        gui->CloseScene(0x31);
        s0c0.Set(*LocString(0x5b68d).GetText());
        sE8.Set(*LocString(0x5b68e).GetText());
        i298.Set(1);
        gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
        {
            GUIScene *scene;
            GameModeController *controller;
            if (gui && (scene = gui->Scene(0x27)) && !scene->shown && g_clientExoApp &&
                (controller = g_clientExoApp->gameModeController) && controller->currentMode == 8)
            {
                OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
                if (features->hasLoggedIn.Get())
                {
                    PopupData popup;
                    popup.first.AssignText(*LocString(0x5b68e).GetText());
                    *(bool *)&popup.showInputBox = false;
                    popup.locs28[0].SetStringId(0x4f76b);
                    popup.slots[0].Assign(L"GUILogin.ErrorResult");
                    gui->ShowPopup(&popup);
                }
            }
        }
        if (g_clientExoApp->GetParty())
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddConnectionLostAlert();
        }
        break;
    case 6:
        if (!EclipseGame::Get())
        {
            break;
        }
        gui->CloseScene(0x31);
        s0c0.Set(*LocString(0x5b68f).GetText());
        sE8.Set(*LocString(0x5b690).GetText());
        i298.Set(1);
        if (g_clientExoApp->GetParty())
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddConnectionLostAlert();
        }
        break;
    case 7: {
        gui->CloseScene(0x31);
        gui->HideAndUnstack(0x33);
        flag308 = false;
        flag309 = false;
        b258.Set(false);
        b268.Set(false);
        ECBase::ECString text(*LocString(0x5b68e).GetText());
        PopupData popup;
        popup.first.AssignText(text);
        *(bool *)&popup.showInputBox = false;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
        gui->ShowPopup(&popup);
        break;
    }
    }
    return true;
}

// FUNCTION: 0x0061D540
bool GUI::GUILogin::HandleMessage_CancelAccountCreationMessage(void *message)
{
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    int id;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        gui->HideAndUnstack(0x33);
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
        id = 0x27;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        features->vec11C.push_back(id);
        flag308 = false;
        flag309 = false;
        b258.Set(false);
        b268.Set(false);
    }
    s138.Set(L"");
    return true;
}

// FUNCTION: 0x0061D650
bool GUI::GUILogin::HandleMessage_ViewTOSMessage(void *message)
{
    ResetTOSText();
    EclipseGame::Get()->GetOnlineFeatures()->RequestTermsOfService();
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        int id = 0x35;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        features->vec11C.push_back(id);
    }
    return true;
}

// FUNCTION: 0x0061D6B0
bool GUI::GUILogin::HandleMessage_CancelTOSMessage(void *message)
{
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        b258.Set(false);
        b268.Set(false);
        gui->HideAndUnstack(0x35);
        if (!flag308)
        {
            EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
            int id = 0x27;
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            features->vec11C.push_back(id);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0061D750
void GUI::GUILogin::FillLanguageList()
{
    AddLanguageEntry("EN", 0x5fece);
    AddLanguageEntry("FR", 0x5fecf);
    AddLanguageEntry("DE", 0x5fed0);
    AddLanguageEntry("IT", 0x5fed1);
    AddLanguageEntry("ES", 0x5fed2);
    AddLanguageEntry("PL", 0x5fed3);
    AddLanguageEntry("RU", 0x5ff00);
    AddLanguageEntry("HU", 0x5ff01);
    AddLanguageEntry("CS", 0x5ff02);
    SelectDefaultCountry();
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelAccountCreationMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061E3F0;

template <> inline Handler_0x0061E3F0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_CancelAccountCreationMessage);
}

// FUNCTION: 0x0061D970 MessageFactoryRegistry::RegisterText<DoLoginMessage>

// FUNCTION: 0x0061DA30 MessageFactoryRegistry::RegisterText<DoLogoutMessage>

// FUNCTION: 0x0061DAF0 MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>

// FUNCTION: 0x0061DBB0 MessageFactoryRegistry::RegisterText<ErrorResultMessage>

// FUNCTION: 0x0061DC70 MessageFactoryRegistry::RegisterText<BeginAccountCreationFlowMessage>

// FUNCTION: 0x0061DD30 MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>

// FUNCTION: 0x0061DDF0 MessageFactoryRegistry::RegisterText<UpdateLanguageSelectionMessage>

// FUNCTION: 0x0061DEB0 MessageFactoryRegistry::RegisterText<DoCreateAccountMessage>

// FUNCTION: 0x0061DF70 MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>

// FUNCTION: 0x0061E030 MessageFactoryRegistry::RegisterText<ViewTOSMessage>

// FUNCTION: 0x0061E0F0 MessageFactoryRegistry::RegisterText<CancelTOSMessage>

// FUNCTION: 0x0061E1B0 MessageFactoryRegistry::RegisterText<AcceptTOSMessage>

// FUNCTION: 0x0061E270 MessageFactoryRegistry::RegisterText<HandleOptionChangesMessage>

// FUNCTION: 0x0061E330 MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>

// FUNCTION: 0x0061E3F0
void GUI::GUILogin::RegisterHandler_CancelAccountCreationMessage()
{
    Handler_0x0061E3F0 *h = new Handler_0x0061E3F0();
    if ((CancelAccountCreationMessage::GetType::s_guard & 1) == 0)
    {
        CancelAccountCreationMessage::GetType::s_guard = CancelAccountCreationMessage::GetType::s_guard | 1;
        CancelAccountCreationMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &CancelAccountCreationMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ViewTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061E470;

template <> inline Handler_0x0061E470::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_ViewTOSMessage);
}

// FUNCTION: 0x0061E470
void GUI::GUILogin::RegisterHandler_ViewTOSMessage()
{
    Handler_0x0061E470 *h = new Handler_0x0061E470();
    if ((ViewTOSMessage::GetType::s_guard & 1) == 0)
    {
        ViewTOSMessage::GetType::s_guard = ViewTOSMessage::GetType::s_guard | 1;
        ViewTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ViewTOSMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061E4F0;

template <> inline Handler_0x0061E4F0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUILogin::HandleMessage_CancelTOSMessage);
}

// FUNCTION: 0x0061E4F0
void GUI::GUILogin::RegisterHandler_CancelTOSMessage()
{
    Handler_0x0061E4F0 *h = new Handler_0x0061E4F0();
    if ((CancelTOSMessage::GetType::s_guard & 1) == 0)
    {
        CancelTOSMessage::GetType::s_guard = CancelTOSMessage::GetType::s_guard | 1;
        CancelTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &CancelTOSMessage::s_classInfo, h);
}

// FUNCTION: 0x0061E590
void GUI::GUILogin::ShowErrorResult(int result, int a, const wchar_t *b)
{
    if (!g_clientExoApp)
    {
        return;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (!gui)
    {
        return;
    }
    ECBase::ECString errorText;
    if (!EclipseGame::Get()->GetOnlineFeatures()->prcRebootFlag)
    {
        gui->CloseScene(0x31);
    }
    else
    {
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
    }
    PopupData popup;
    bool show = !gui->Scene(0x27)->shown;
    switch (result)
    {
    case -205:
    case -203:
        HandleLoginState(5);
        return;
    case -204:
        HandleLoginState(6);
        break;
    case 122:
        popup.first.AssignText(*LocString(0x5b68b).GetText());
        show = true;
        goto display;
    case 21:
        errorText = EclipseGame::Get()->GetOnlineFeatures()->GetErrorMessage(21, a, (int)b);
        popup.first.AssignText(errorText);
        if (flag308)
        {
            EclipseGame::Get()->GetOnlineFeatures()->CancelLogin();
            flag309 = false;
        }
        goto display;
    default:
        errorText = EclipseGame::Get()->GetOnlineFeatures()->GetErrorMessage(result, a, (int)b);
        popup.first.AssignText(errorText);
        show = true;
    display:
        *(unsigned char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUILogin.ErrorResult");
        if (show)
        {
            gui->ShowPopup(&popup);
        }
    }
}

// FUNCTION: 0x0061E850
void GUI::GUILogin::RegisterMessageHandlers()
{
    GUILogin *self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_DoLoginMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_DoLogoutMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_DoCancelLoginMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_ErrorResultMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_BeginAccountCreationFlowMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_UpdateCountrySelectionMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_UpdateLanguageSelectionMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_DoCreateAccountMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_CancelAccountCreationMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_ViewTOSMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_CancelTOSMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_AcceptTOSMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_HandleOptionChangesMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_SetForwardingIdMessage();
}

// The executable leaves the return value unspecified.

// FUNCTION: 0x0061E900
void GUI::GUILogin::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUILogin::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x0061E950
GUI::GUILogin::GUILogin()
    : GUIScene(L"Login", L"login", 6, 0, 0x20), d2a8(ECBase::ECDynArray<GUIISOEntry *>(0)),
      d2c4(ECBase::ECDynArray<GUIISOEntry *>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILogin", this);

    AddNamedMember(L"LoginTitle", &s0c0);
    AddNamedMember(L"LoginDescription", &sE8);
    AddNamedMember(L"Email", &s110);
    AddNamedMember(L"Password", &s138);
    AddNamedMember(L"Password2", &s160);
    AddNamedMember(L"DOBDay", &i188);
    AddNamedMember(L"DOBMonth", &i198);
    AddNamedMember(L"DOBYear", &i1a8);
    AddNamedMember(L"Language", &s1b8);
    AddNamedMember(L"CountryIndex", &i1e0);
    AddNamedMember(L"LanguageIndex", &i1f0);
    AddNamedMember(L"LocaleLanguageIndex", &i200);
    AddNamedMember(L"BWContact", &b210);
    AddNamedMember(L"Contact", &b220);
    AddNamedMember(L"TOSText", &s230);
    AddNamedMember(L"TOSAgree", &b258);
    AddNamedMember(L"TOSRead", &b268);
    AddNamedMember(L"TOSLoaded", &b278);
    AddNamedMember(L"CustomLanguageSelected", &b288);
    AddNamedMember(L"LoginReason", &i298);
    AddNamedMember(L"CountryList", &d2a8);
    AddNamedMember(L"LanguageList", &d2c4);
    AddNamedMember(L"ForwardingPurchaseId", &s2e0);

    MessageFactoryRegistry::Get()->RegisterText<DoLoginMessage>(L"DoLoginMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoLogoutMessage>(L"DoLogoutMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoCancelLoginMessage>(L"DoCancelLoginMessage");
    MessageFactoryRegistry::Get()->RegisterText<ErrorResultMessage>(L"ErrorResultMessage");
    MessageFactoryRegistry::Get()->RegisterText<BeginAccountCreationFlowMessage>(L"BeginAccountCreationFlowMessage");
    MessageFactoryRegistry::Get()->RegisterText<UpdateCountrySelectionMessage>(L"UpdateCountrySelectionMessage");
    MessageFactoryRegistry::Get()->RegisterText<UpdateLanguageSelectionMessage>(L"UpdateLanguageSelectionMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoCreateAccountMessage>(L"DoCreateAccountMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelAccountCreationMessage>(L"CancelAccountCreationMessage");
    MessageFactoryRegistry::Get()->RegisterText<ViewTOSMessage>(L"ViewTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelTOSMessage>(L"CancelTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<AcceptTOSMessage>(L"AcceptTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<HandleOptionChangesMessage>(L"HandleOptionChangesMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetForwardingIdMessage>(L"SetForwardingIdMessage");

    s2e0.Set(L"");
    flag308 = false;
    flag309 = false;
    flag30a = 0;
    sE8.Set(L"");
    i1e0.Set(0);
    i1f0.Set(0);
    i200.Set(0);
    b278.Set(false);
    b288.Set(false);
    b210.Set(true);
}

// FUNCTION: 0x0061D970 MessageFactoryRegistry::RegisterText<DoLoginMessage>

// FUNCTION: 0x0061DA30 MessageFactoryRegistry::RegisterText<DoLogoutMessage>

// FUNCTION: 0x0061DAF0 MessageFactoryRegistry::RegisterText<DoCancelLoginMessage>

// FUNCTION: 0x0061DBB0 MessageFactoryRegistry::RegisterText<ErrorResultMessage>

// FUNCTION: 0x0061DC70 MessageFactoryRegistry::RegisterText<BeginAccountCreationFlowMessage>

// FUNCTION: 0x0061DD30 MessageFactoryRegistry::RegisterText<UpdateCountrySelectionMessage>

// FUNCTION: 0x0061DDF0 MessageFactoryRegistry::RegisterText<UpdateLanguageSelectionMessage>

// FUNCTION: 0x0061DEB0 MessageFactoryRegistry::RegisterText<DoCreateAccountMessage>

// FUNCTION: 0x0061DF70 MessageFactoryRegistry::RegisterText<CancelAccountCreationMessage>

// FUNCTION: 0x0061E030 MessageFactoryRegistry::RegisterText<ViewTOSMessage>

// FUNCTION: 0x0061E0F0 MessageFactoryRegistry::RegisterText<CancelTOSMessage>

// FUNCTION: 0x0061E1B0 MessageFactoryRegistry::RegisterText<AcceptTOSMessage>

// FUNCTION: 0x0061E270 MessageFactoryRegistry::RegisterText<HandleOptionChangesMessage>

// FUNCTION: 0x0061E330 MessageFactoryRegistry::RegisterText<SetForwardingIdMessage>

// FUNCTION: 0x0061C110 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0061C190
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUIISOEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0061C210 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0061C230 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0061C260
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> >::GetValue()
{
    GUIISOEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x0061C440 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0061CB60 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
