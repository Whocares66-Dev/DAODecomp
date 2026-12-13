// The original translation unit of the object 0x006191A0..0x0061FBA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ErrorResultMessage.h"
#include "SetForwardingIdMessage.h"
#include "GUI/GUILogin.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CCParty.h"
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
#include "PRCGUIShared.h"
#include "ContentManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "BuyDownloadMessage.h"
#include "PopupData.h"
#include "GameModeController.h"
#include "Game/ScriptConstants.h"
#include "Eclipse/IGraphicsInternal.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "SmartData/IndexedPointerArrayTraits.h"
#undef GetClassInfo
#undef RegisterClass

extern template void ECBase::PoolString::resize(ECBase::PoolString::size_type);

extern CClientOptions *g_ClientOptions;

extern Eclipse::IGraphicsInternal *g_graphics;

Messages::ClassInfo ErrorResultMessage::s_classInfo = {-1, 0};

Messages::ClassInfo GUI::GUILogin::s_classInfo = {-1, 0};

Messages::ClassInfo DoLoginMessage::s_classInfo = {-1, 0};

Messages::ClassInfo DoLogoutMessage::s_classInfo = {-1, 0};

Messages::ClassInfo DoCancelLoginMessage::s_classInfo = {-1, 0};

Messages::ClassInfo BeginAccountCreationFlowMessage::s_classInfo = {-1, 0};

Messages::ClassInfo DoCreateAccountMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CancelAccountCreationMessage::s_classInfo = {-1, 0};

Messages::ClassInfo ViewTOSMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CancelTOSMessage::s_classInfo = {-1, 0};

Messages::ClassInfo AcceptTOSMessage::s_classInfo = {-1, 0};

Messages::ClassInfo UpdateCountrySelectionMessage::s_classInfo = {-1, 0};

Messages::ClassInfo UpdateLanguageSelectionMessage::s_classInfo = {-1, 0};

Messages::ClassInfo HandleOptionChangesMessage::s_classInfo = {-1, 0};

Messages::ClassInfo SetForwardingIdMessage::s_classInfo = {-1, 0};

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
    this->email.Set(email);
}

// FUNCTION: 0x006193B0
bool GUI::GUILogin::HandleMessage(const BeginAccountCreationFlowMessage &message)
{
    EclipseGame::Get()->GetOnlineFeatures()->BeginAccountCreationFlow();
    return true;
}

// FUNCTION: 0x006193D0
bool GUI::GUILogin::HandleMessage(const UpdateLanguageSelectionMessage &message)
{
    languageIndex.Set(message.languageIndex);
    customLanguageSelected.Set(true);
    return true;
}

// FUNCTION: 0x00619410
bool GUI::GUILogin::HandleMessage(const SetForwardingIdMessage &message)
{
    forwardingPurchaseId.Set(message.name);
    return true;
}

// FUNCTION: 0x00619430
void GUI::GUILogin::ResetTOSText()
{
    LocString text(0x5ff2a);
    tosText.Set(*text.GetText());
    tosLoaded.Set(false);
}

// FUNCTION: 0x006194E0
void GUI::GUILogin::ResetAccountCreationChoices()
{
    dobDay.Set(0);
    dobMonth.Set(0);
    dobYear.Set(0);
    countryIndex.Set(0);
    languageIndex.Set(0);
}

// From src/Messaging/0x00619550_DoLoginMessage_Create.cpp
// FUNCTION: 0x00619550
Messages::Message *__cdecl DoLoginMessage::Create()
{
    return new DoLoginMessage();
}

// From src/Messaging/0x006195B0_DoLogoutMessage_Create.cpp
// FUNCTION: 0x006195B0
Messages::Message *DoLogoutMessage::Create()
{
    return new DoLogoutMessage;
}

// From src/Messaging/0x00619610_DoCancelLoginMessage_Create.cpp
// FUNCTION: 0x00619610
Messages::Message *__cdecl DoCancelLoginMessage::Create()
{
    return new DoCancelLoginMessage();
}

// From src/Messaging/0x00619670_ErrorResultMessage_Create.cpp
// FUNCTION: 0x00619670
Messages::Message *ErrorResultMessage::Create()
{
    return new ErrorResultMessage();
}

// From src/Messaging/0x006196E0_BeginAccountCreationFlowMessage_Create.cpp
// FUNCTION: 0x006196E0
Messages::Message *__cdecl BeginAccountCreationFlowMessage::Create()
{
    return new BeginAccountCreationFlowMessage();
}

// From src/Messaging/0x00619740_UpdateCountrySelectionMessage_Create.cpp
// FUNCTION: 0x00619740
Messages::Message *UpdateCountrySelectionMessage::Create()
{
    return new UpdateCountrySelectionMessage();
}

// From src/Messaging/0x006197C0_UpdateLanguageSelectionMessage_Create.cpp
// FUNCTION: 0x006197C0
Messages::Message *UpdateLanguageSelectionMessage::Create()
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
Messages::Message *CancelAccountCreationMessage::Create()
{
    return new CancelAccountCreationMessage();
}

// From src/Messaging/0x00619900_ViewTOSMessage_Create.cpp
// FUNCTION: 0x00619900
Messages::Message *__cdecl ViewTOSMessage::Create()
{
    return new ViewTOSMessage();
}

// From src/Messaging/0x00619960_CancelTOSMessage_Create.cpp
// FUNCTION: 0x00619960
Messages::Message *CancelTOSMessage::Create()
{
    return new CancelTOSMessage();
}

// From src/Messaging/0x006199C0_AcceptTOSMessage_Create.cpp
// FUNCTION: 0x006199C0
Messages::Message *AcceptTOSMessage::Create()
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
Messages::Message *SetForwardingIdMessage::Create()
{
    return new SetForwardingIdMessage();
}

// FUNCTION: 0x00619AF0 GUI::GUIScene::StaticClassInfo

// From src/Messaging/0x00619B50_DoLoginMessage_GetType.cpp
// FUNCTION: 0x00619B50
Messages::ClassInfo *DoLoginMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00619B80_DoLoginMessage_Clone.cpp
// FUNCTION: 0x00619B80
Messages::Message *DoLoginMessage::Clone()
{
    return new DoLoginMessage(*this);
}

// From src/Messaging/0x00619BF0_DoLoginMessage_InitType.cpp
// FUNCTION: 0x00619BF0
void DoLoginMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x00619C10_DoLoginMessage_GetName.cpp
// FUNCTION: 0x00619C10
ECBase::ECString *DoLoginMessage::GetName()
{
    static ECBase::ECString s_name(L"DoLoginMessage");
    return &s_name;
}

// From src/Messaging/0x00619C80_DoLogoutMessage_GetType.cpp
// FUNCTION: 0x00619C80
Messages::ClassInfo *DoLogoutMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00619CB0_DoLogoutMessage_Clone.cpp
// FUNCTION: 0x00619CB0
Messages::Message *DoLogoutMessage::Clone()
{
    DoLogoutMessage *p = new DoLogoutMessage(*this);
    return p;
}

// From src/Messaging/0x00619D20_DoLogoutMessage_InitType.cpp
// FUNCTION: 0x00619D20
void DoLogoutMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x00619D40_DoLogoutMessage_GetName.cpp
// FUNCTION: 0x00619D40
ECBase::ECString *DoLogoutMessage::GetName()
{
    static ECBase::ECString s_name(L"DoLogoutMessage");
    return &s_name;
}

// From src/Messaging/0x00619DB0_DoCancelLoginMessage_GetType.cpp
// FUNCTION: 0x00619DB0
Messages::ClassInfo *DoCancelLoginMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00619DE0_DoCancelLoginMessage_Clone.cpp
// FUNCTION: 0x00619DE0
Messages::Message *DoCancelLoginMessage::Clone()
{
    return new DoCancelLoginMessage(*this);
}

// From src/Messaging/0x00619E50_DoCancelLoginMessage_InitType.cpp
// FUNCTION: 0x00619E50
void DoCancelLoginMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x00619E70_DoCancelLoginMessage_GetName.cpp
// FUNCTION: 0x00619E70
ECBase::ECString *DoCancelLoginMessage::GetName()
{
    static ECBase::ECString s_name(L"DoCancelLoginMessage");
    return &s_name;
}

// From src/Messaging/0x00619EE0_BeginAccountCreationFlowMessage_GetType.cpp
// FUNCTION: 0x00619EE0
Messages::ClassInfo *BeginAccountCreationFlowMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00619F10_BeginAccountCreationFlowMessage_Clone.cpp
// FUNCTION: 0x00619F10
Messages::Message *BeginAccountCreationFlowMessage::Clone()
{
    return new BeginAccountCreationFlowMessage(*this);
}

// From src/Messaging/0x00619F80_BeginAccountCreationFlowMessage_InitType.cpp
// FUNCTION: 0x00619F80
void BeginAccountCreationFlowMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x00619FA0_BeginAccountCreationFlowMessage_GetName.cpp
// FUNCTION: 0x00619FA0
ECBase::ECString *BeginAccountCreationFlowMessage::GetName()
{
    static ECBase::ECString s_name(L"BeginAccountCreationFlowMessage");
    return &s_name;
}

// From src/Messaging/0x0061A010_DoCreateAccountMessage_GetType.cpp
// FUNCTION: 0x0061A010
Messages::ClassInfo *DoCreateAccountMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A040_DoCreateAccountMessage_Clone.cpp
// FUNCTION: 0x0061A040
Messages::Message *DoCreateAccountMessage::Clone()
{
    return new DoCreateAccountMessage(*this);
}

// From src/Messaging/0x0061A0B0_DoCreateAccountMessage_InitType.cpp
// FUNCTION: 0x0061A0B0
void DoCreateAccountMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061A0D0_DoCreateAccountMessage_GetName.cpp
// FUNCTION: 0x0061A0D0
ECBase::ECString *DoCreateAccountMessage::GetName()
{
    static ECBase::ECString s_name(L"DoCreateAccountMessage");
    return &s_name;
}

// From src/Messaging/0x0061A140_CancelAccountCreationMessage_GetType.cpp
// FUNCTION: 0x0061A140
Messages::ClassInfo *CancelAccountCreationMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A170_CancelAccountCreationMessage_Clone.cpp
// FUNCTION: 0x0061A170
Messages::Message *CancelAccountCreationMessage::Clone()
{
    return new CancelAccountCreationMessage(*this);
}

// From src/Messaging/0x0061A1E0_CancelAccountCreationMessage_InitType.cpp
// FUNCTION: 0x0061A1E0
void CancelAccountCreationMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061A200_CancelAccountCreationMessage_GetName.cpp
// FUNCTION: 0x0061A200
ECBase::ECString *CancelAccountCreationMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelAccountCreationMessage");
    return &s_name;
}

// From src/Messaging/0x0061A270_ViewTOSMessage_GetType.cpp
// FUNCTION: 0x0061A270
Messages::ClassInfo *ViewTOSMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A2A0_ViewTOSMessage_Clone.cpp
// FUNCTION: 0x0061A2A0
Messages::Message *ViewTOSMessage::Clone()
{
    return new ViewTOSMessage(*this);
}

// From src/Messaging/0x0061A310_ViewTOSMessage_InitType.cpp
// FUNCTION: 0x0061A310
void ViewTOSMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061A330_ViewTOSMessage_GetName.cpp
// FUNCTION: 0x0061A330
ECBase::ECString *ViewTOSMessage::GetName()
{
    static ECBase::ECString s_name(L"ViewTOSMessage");
    return &s_name;
}

// From src/Messaging/0x0061A3A0_CancelTOSMessage_GetType.cpp
// FUNCTION: 0x0061A3A0
Messages::ClassInfo *CancelTOSMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A3D0_CancelTOSMessage_Clone.cpp
// FUNCTION: 0x0061A3D0
Messages::Message *CancelTOSMessage::Clone()
{
    return new CancelTOSMessage(*this);
}

// From src/Messaging/0x0061A440_CancelTOSMessage_InitType.cpp
// FUNCTION: 0x0061A440
void CancelTOSMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061A460_CancelTOSMessage_GetName.cpp
// FUNCTION: 0x0061A460
ECBase::ECString *CancelTOSMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelTOSMessage");
    return &s_name;
}

// From src/Messaging/0x0061A4D0_AcceptTOSMessage_GetType.cpp
// FUNCTION: 0x0061A4D0
Messages::ClassInfo *AcceptTOSMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A500_AcceptTOSMessage_Clone.cpp
// FUNCTION: 0x0061A500
Messages::Message *AcceptTOSMessage::Clone()
{
    return new AcceptTOSMessage(*this);
}

// From src/Messaging/0x0061A570_AcceptTOSMessage_InitType.cpp
// FUNCTION: 0x0061A570
void AcceptTOSMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061A590_AcceptTOSMessage_GetName.cpp
// FUNCTION: 0x0061A590
ECBase::ECString *AcceptTOSMessage::GetName()
{
    static ECBase::ECString s_name(L"AcceptTOSMessage");
    return &s_name;
}

// From src/Messaging/0x0061A600_UpdateCountrySelectionMessage_GetType.cpp
// FUNCTION: 0x0061A600
Messages::ClassInfo *UpdateCountrySelectionMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A630_UpdateCountrySelectionMessage_Clone.cpp
// FUNCTION: 0x0061A630
Messages::Message *UpdateCountrySelectionMessage::Clone()
{
    return new UpdateCountrySelectionMessage(*this);
}

// From src/Messaging/0x0061A6A0_UpdateCountrySelectionMessage_InitType.cpp
// FUNCTION: 0x0061A6A0
void UpdateCountrySelectionMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061A6C0_UpdateCountrySelectionMessage_GetName.cpp
// FUNCTION: 0x0061A6C0
ECBase::ECString *UpdateCountrySelectionMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateCountrySelectionMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void UpdateCountrySelectionMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&countryIndex);
}

// From src/Messaging/0x0061A730_UpdateLanguageSelectionMessage_GetType.cpp
// FUNCTION: 0x0061A730
Messages::ClassInfo *UpdateLanguageSelectionMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A760_UpdateLanguageSelectionMessage_Clone.cpp
// FUNCTION: 0x0061A760
Messages::Message *UpdateLanguageSelectionMessage::Clone()
{
    return new UpdateLanguageSelectionMessage(*this);
}

// From src/Messaging/0x0061A7D0_UpdateLanguageSelectionMessage_InitType.cpp
// FUNCTION: 0x0061A7D0
void UpdateLanguageSelectionMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061A7F0_UpdateLanguageSelectionMessage_GetName.cpp
// FUNCTION: 0x0061A7F0
ECBase::ECString *UpdateLanguageSelectionMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateLanguageSelectionMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void UpdateLanguageSelectionMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&languageIndex);
}

// From src/Messaging/0x0061A860_ErrorResultMessage_GetType.cpp
// FUNCTION: 0x0061A860
Messages::ClassInfo *ErrorResultMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A890_ErrorResultMessage_Clone.cpp
// FUNCTION: 0x0061A890
Messages::Message *ErrorResultMessage::Clone()
{
    return new ErrorResultMessage(*this);
}

// From src/Messaging/0x0061A900_ErrorResultMessage_InitType.cpp
// FUNCTION: 0x0061A900
void ErrorResultMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x0061A920
void ErrorResultMessage::Read(Messages::DataStream *input)
{
    input->ReadInt32(&errorCode);
    input->ReadString(&text);
}

// From src/Messaging/0x0061A950_ErrorResultMessage_GetName.cpp
// FUNCTION: 0x0061A950
ECBase::ECString *ErrorResultMessage::GetName()
{
    static ECBase::ECString s_name(L"ErrorResultMessage");
    return &s_name;
}

// From src/Messaging/0x0061A9C0_HandleOptionChangesMessage_GetType.cpp
// FUNCTION: 0x0061A9C0
Messages::ClassInfo *HandleOptionChangesMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061A9F0_HandleOptionChangesMessage_Clone.cpp
// FUNCTION: 0x0061A9F0
Messages::Message *HandleOptionChangesMessage::Clone()
{
    return new HandleOptionChangesMessage(*this);
}

// From src/Messaging/0x0061AA60_HandleOptionChangesMessage_InitType.cpp
// FUNCTION: 0x0061AA60
void HandleOptionChangesMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061AA80_HandleOptionChangesMessage_GetName.cpp
// FUNCTION: 0x0061AA80
ECBase::ECString *HandleOptionChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"HandleOptionChangesMessage");
    return &s_name;
}

// From src/Messaging/0x0061AAF0_SetForwardingIdMessage_GetType.cpp
// FUNCTION: 0x0061AAF0
Messages::ClassInfo *SetForwardingIdMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0061AB20_SetForwardingIdMessage_Clone.cpp
// FUNCTION: 0x0061AB20
Messages::Message *SetForwardingIdMessage::Clone()
{
    return new SetForwardingIdMessage(*this);
}

// From src/Messaging/0x0061AB90_SetForwardingIdMessage_InitType.cpp
// FUNCTION: 0x0061AB90
void SetForwardingIdMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0061ABB0_SetForwardingIdMessage_GetName.cpp
// FUNCTION: 0x0061ABB0
ECBase::ECString *SetForwardingIdMessage::GetName()
{
    static ECBase::ECString s_name(L"SetForwardingIdMessage");
    return &s_name;
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void SetForwardingIdMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&name);
}

// FUNCTION: 0x0061AC20
void GUI::GUILogin::Close()
{
    GUIScene::Close();
    if (!forwardingPurchaseId.GetValueAddress()->empty())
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
                    message.name = *forwardingPurchaseId.Get();
                    Messages::Send(&message, target);
                }
            }
        }
        if (!accountCreationFlow)
        {
            forwardingPurchaseId.Set(L"");
        }
    }
}

// FUNCTION: 0x0061AD40
bool GUI::GUILogin::HandleMessage(const DoLoginMessage &message)
{
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0)
    {
        char tag[16];
        g_clientExoApp->guiSystem->ShowScene(ScriptConst::GUI_LOGIN_CONNECTING);
        tag[0] = 0;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        ECBase::ECString tmp(*email.GetValueAddress());
        features->strA = tmp;
        features->accountName.Set(features->strA);
        tmp = *password.GetValueAddress();
        features->str6BB0 = tmp;
        features->Login();
    }
    return true;
}

// FUNCTION: 0x0061AE50
bool GUI::GUILogin::HandleMessage(const DoLogoutMessage &message)
{
    EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
    password.Set(L"");
    password2.Set(L"");
    loginDescription.Set(*LocString(0x5c60f).GetText());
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
bool GUI::GUILogin::HandleMessage(const HandleOptionChangesMessage &message)
{
    if (g_ClientOptions->enableOnlineFeatures.Get())
    {
        if (EclipseGame::Get()->GetOnlineFeatures()->isConnected == 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->BeginConnect();
        }
    }
    if (!g_ClientOptions->enableOnlineFeatures.Get())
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
bool GUI::GUILogin::HandleMessage(const DoCancelLoginMessage &message)
{
    if (!accountCreationFlow)
    {
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
    }
    else
    {
        EclipseGame::Get()->GetOnlineFeatures()->CancelLogin();
        tosAcceptanceSent = false;
    }
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            gs->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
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
bool GUI::GUILogin::HandleMessage(const ::ErrorResultMessage &messageRef)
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
bool GUI::GUILogin::HandleMessage(const AcceptTOSMessage &message)
{
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        tosAgree.Set(true);
        tosRead.Set(true);
        gui->HideAndUnstack(LoginViewTOS);
        if (!accountCreationFlow)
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
        if (loginDescription.GetValueAddress()->empty() || EclipseGame::Get()->GetOnlineFeatures()->isLoggedIn == 0)
        {
            loginDescription.Set(*LocString(0x5c60f).GetText());
        }
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (!features->strA.empty())
        {
            name = EclipseGame::Get()->GetOnlineFeatures()->strA;
            if (EclipseGame::Get()->GetOnlineFeatures()->isLoggedIn != 0)
            {
                password.Set(L"********");
            }
            else
            {
                password.Set(L"");
                password2.Set(L"");
                EclipseGame::Get()->GetOnlineFeatures()->ClearSavedLogin();
            }
        }
        else
        {
            name = EclipseGame::Get()->GetOnlineFeatures()->strA;
        }
        bwContact.Set(true);
    }
    email.Set(name);
    GUI::GUIScene::OnShow();
}

// FUNCTION: 0x0061B4E0
bool GUI::GUILogin::HandleMessage(const UpdateCountrySelectionMessage &message)
{
    int index = message.countryIndex;
    if (countryIndex.Get() != index)
    {
        countryIndex.Set(index);
        const ECBase::ECString &code = *(*countryList.GetValueAddress())[countryIndex.Get()]->isoCode.GetValueAddress();
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        features->str6C20 = code;
        tosAgree.Set(false);
        tosRead.Set(false);
    }
    return true;
}

// FUNCTION: 0x0061B590
bool GUI::GUILogin::StoreAccountCreationDetails()
{
    if (EclipseGame::Get() != 0)
    {
        int selectedCountry = countryIndex.Get();
        GUIISOEntry *country = (*countryList.GetValueAddress())[selectedCountry];
        int selectedLanguage = languageIndex.Get();
        GUIISOEntry *languageEntry = (*languageList.GetValueAddress())[selectedLanguage];
        bool flag = bwContact.Get();
        EclipseGame::Get()->GetOnlineFeatures()->subscribeToNewsletter = flag;
        EclipseGame::Get()->GetOnlineFeatures()->CreateAccount(
            *email.GetValueAddress(), *password.GetValueAddress(), dobMonth.Get(), dobDay.Get(), dobYear.Get(),
            *country->isoCode.GetValueAddress(), *languageEntry->isoCode.GetValueAddress(), contact.Get(), 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x0061B760
void GUI::GUILogin::SetTOSText(char *text)
{
    int len = GUTF8Util::GetLength(text, -1);
    ECBase::ECString s;
    s.resize(len);
    GUTF8Util::DecodeString(&s[0], text, -1);
    tosText.Set(s);
    tosLoaded.Set(true);
}

// FUNCTION: 0x0061BD50
GUIISOEntry::GUIISOEntry(const ECBase::ECString *code, const ECBase::ECString *displayName)
    : isoCode(ECBase::ECString()), name(ECBase::ECString())
{
    AddNamedMember(L"ISOCode", &isoCode);
    AddNamedMember(L"Name", &name);
    isoCode.Set(*code);
    name.Set(*displayName);
}

// FUNCTION: 0x0061BF10
bool GUI::GUILogin::HandleMessage(const DoCreateAccountMessage &message)
{
    if (tosAgree.Get() && tosRead.Get())
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->accountCreationAvailable != 0)
        {
            if (!tosAcceptanceSent)
            {
                EclipseGame::Get()->GetOnlineFeatures()->AcceptTermsOfService(tosAgree.Get());
                tosAcceptanceSent = true;
            }
            else
            {
                return StoreAccountCreationDetails();
            }
        }
        return true;
    }
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        PopupData popup;
        popup.first.AssignText(*LocString(0x5b68a).GetText());
        popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUILogin.ErrorResult");
        gui->ShowPopup(&popup);
    }
    return false;
}

// FUNCTION: 0x0061C110 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0061C190 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry *> >::GetMemberName

// FUNCTION: 0x0061C210 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0061C230 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0061C260 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> >::GetValue

// FUNCTION: 0x0061C2C0
void GUI::GUILogin::SelectDefaultCountry()
{
    localeLanguageIndex.Set(0);
    ECBase::ECDynArray<GUIISOEntry *> languages(*languageList.GetValueAddress());
    ECBase::ECString setting(*g_ClientOptions->locale.GetValueAddress());
    ECBase::ECString code = setting.ToUpperAscii().CheckedSubstring(0, 2);
    int count = languages.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        if (languages[i]->isoCode.GetValueAddress()->operator==(code))
        {
            localeLanguageIndex.Set(i);
            break;
        }
    }
}

// FUNCTION: 0x0061C440 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0061C4C0
void GUI::GUILogin::ClearCountryList()
{
    countryList.GetValueAddress()->DestroyAll(0);
    countryList.NotifyObservers();
}

// FUNCTION: 0x0061C4F0
void GUI::GUILogin::ClearLanguageList()
{
    languageList.GetValueAddress()->DestroyAll(0);
    languageList.NotifyObservers();
}

// FUNCTION: 0x0061C520
void GUI::GUILogin::AddCountryEntry(const char *code, const char *name, bool select)
{
    ECBase::ECString wideName;
    ECBase::ECString wideCode(code);
    wideName.resize(GUTF8Util::GetLength(name, -1));
    GUTF8Util::DecodeString(&wideName[0], name, -1);
    GUIISOEntry *entry = new GUIISOEntry(&wideCode, &wideName);
    ECBase::ECDynArray<GUIISOEntry *> *list = countryList.GetValueAddressForChange();
    list->push_back(entry);
    countryList.NotifyObservers();
    if (select == true)
    {
        countryIndex.Set(countryList.GetValueAddress()->InlineSize() - 1);
    }
}

// FUNCTION: 0x0061C680
void GUI::GUILogin::AddLanguageEntry(const ECBase::ECString &isoCode, unsigned int stringRef)
{
    LocString text(stringRef);
    GUIISOEntry *entry = new GUIISOEntry(&isoCode, text.GetText());
    ECBase::ECDynArray<GUIISOEntry *> *list = languageList.GetValueAddress();
    list->push_back(entry);
    languageList.NotifyObservers();
}

// FUNCTION: 0x0061C760
GUI::GUILogin::~GUILogin()
{
    ClearCountryList();
    ClearLanguageList();
}

// FUNCTION: 0x0061C950 [thunk]:GUI::GUILogin::`vector deleting destructor'

// FUNCTION: 0x0061C960 [thunk]:GUI::GUILogin::`vector deleting destructor'

// FUNCTION: 0x0061C970 [thunk]:GUI::GUILogin::`vector deleting destructor'

// FUNCTION: 0x0061C980
inline Messages::ClassInfo *GUI::GUILogin::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0061C9B0
inline void GUI::GUIScene::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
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

// The GUIScene deleting destructor and its three thunks also serve GUICharGenBase.
// FUNCTION: 0x0061CAD0 [thunk]:GUI::GUIScene::`vector deleting destructor'

// FUNCTION: 0x0061CAE0
inline Messages::ClassInfo *GUI::GUIScene::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0061CAF0
SmartData::SmartObject *GUI::GUIScene::Clone()
{
    return new GUIScene(*this);
}

// FUNCTION: 0x00733C40 [thunk]:GUI::GUIScene::`vector deleting destructor'

// FUNCTION: 0x00733C50 [thunk]:GUI::GUIScene::`vector deleting destructor'

// FUNCTION: 0x00733C90 GUI::GUIScene::`scalar deleting destructor'

// FUNCTION: 0x0061CB60 SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0061CBE0
GUI::GUILogin::GUILogin(const GUILogin &other)
    : GUIScene(other), loginTitle(other.loginTitle), loginDescription(other.loginDescription), email(other.email),
      password(other.password), password2(other.password2), dobDay(other.dobDay), dobMonth(other.dobMonth),
      dobYear(other.dobYear), language(other.language), countryIndex(other.countryIndex),
      languageIndex(other.languageIndex), localeLanguageIndex(other.localeLanguageIndex), bwContact(other.bwContact),
      contact(other.contact), tosText(other.tosText), tosAgree(other.tosAgree), tosRead(other.tosRead),
      tosLoaded(other.tosLoaded), customLanguageSelected(other.customLanguageSelected), loginReason(other.loginReason),
      countryList(other.countryList), languageList(other.languageList), forwardingPurchaseId(other.forwardingPurchaseId)
{
    accountCreationFlow = other.accountCreationFlow;
    tosAcceptanceSent = other.tosAcceptanceSent;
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
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (!gui)
    {
        return true;
    }
    switch (status)
    {
    case LoginStateSuccess:
        if (!EclipseGame::Get()->GetOnlineFeatures()->prcRebootFlag)
        {
            gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
        }
        if (!accountCreationFlow)
        {
            gui->HideAndUnstack(ScriptConst::GUI_LOGIN);
            loginTitle.Set(*LocString(0x5b689).GetText());
            loginDescription.Set(*LocString(0x5faa1).GetText());
            loginReason.Set(0);
        }
        else
        {
            gui->HideAndUnstack(ScriptConst::GUI_LOGIN_NEW_ACCOUNT);
            loginTitle.Set(*LocString(0x5b689).GetText());
            loginDescription.Set(*LocString(0x5b68c).GetText());
            loginReason.Set(0);
            int scene = ScriptConst::GUI_LOGIN;
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            features->queuedSceneIds.push_back(scene);
        }
        accountCreationFlow = false;
        tosAcceptanceSent = false;
        tosAgree.Set(false);
        tosRead.Set(false);
        break;
    case 5:
        if (!EclipseGame::Get())
        {
            break;
        }
        gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
        loginTitle.Set(*LocString(0x5b68d).GetText());
        loginDescription.Set(*LocString(0x5b68e).GetText());
        loginReason.Set(1);
        gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
        {
            GUIScene *scene;
            GameModeController *controller;
            if (gui && (scene = gui->Scene(ScriptConst::GUI_LOGIN)) && !scene->shown && g_clientExoApp &&
                (controller = g_clientExoApp->gameModeController) && controller->currentMode == ScriptConst::GM_PREGAME)
            {
                OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
                if (features->hasLoggedIn.Get())
                {
                    PopupData popup;
                    popup.first.AssignText(*LocString(0x5b68e).GetText());
                    popup.showInputBox = false;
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
        gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
        loginTitle.Set(*LocString(0x5b68f).GetText());
        loginDescription.Set(*LocString(0x5b690).GetText());
        loginReason.Set(1);
        if (g_clientExoApp->GetParty())
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddConnectionLostAlert();
        }
        break;
    case LoginStateConnectionUnavailable: {
        gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
        gui->HideAndUnstack(ScriptConst::GUI_LOGIN_NEW_ACCOUNT);
        accountCreationFlow = false;
        tosAcceptanceSent = false;
        tosAgree.Set(false);
        tosRead.Set(false);
        ECBase::ECString text(*LocString(0x5b68e).GetText());
        PopupData popup;
        popup.first.AssignText(text);
        popup.showInputBox = false;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
        gui->ShowPopup(&popup);
        break;
    }
    }
    return true;
}

// FUNCTION: 0x0061D540
bool GUI::GUILogin::HandleMessage(const CancelAccountCreationMessage &message)
{
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    int id;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        gui->HideAndUnstack(ScriptConst::GUI_LOGIN_NEW_ACCOUNT);
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
        id = ScriptConst::GUI_LOGIN;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        features->queuedSceneIds.push_back(id);
        accountCreationFlow = false;
        tosAcceptanceSent = false;
        tosAgree.Set(false);
        tosRead.Set(false);
    }
    password.Set(L"");
    return true;
}

// FUNCTION: 0x0061D650
bool GUI::GUILogin::HandleMessage(const ViewTOSMessage &message)
{
    ResetTOSText();
    EclipseGame::Get()->GetOnlineFeatures()->RequestTermsOfService();
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        int id = LoginViewTOS;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        features->queuedSceneIds.push_back(id);
    }
    return true;
}

// FUNCTION: 0x0061D6B0
bool GUI::GUILogin::HandleMessage(const CancelTOSMessage &message)
{
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        tosAgree.Set(false);
        tosRead.Set(false);
        gui->HideAndUnstack(LoginViewTOS);
        if (!accountCreationFlow)
        {
            EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
            int id = ScriptConst::GUI_LOGIN;
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            features->queuedSceneIds.push_back(id);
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

// FUNCTION: 0x0061E570 GUI::GUILogin::`scalar deleting destructor'

// FUNCTION: 0x0061E590
void GUI::GUILogin::ShowErrorResult(int result, int count, const Fesl::FieldError *errors)
{
    if (!g_clientExoApp)
    {
        return;
    }
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (!gui)
    {
        return;
    }
    ECBase::ECString errorText;
    if (!EclipseGame::Get()->GetOnlineFeatures()->prcRebootFlag)
    {
        gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
    }
    else
    {
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
    }
    PopupData popup;
    bool show = !gui->Scene(ScriptConst::GUI_LOGIN)->shown;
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
        errorText = EclipseGame::Get()->GetOnlineFeatures()->GetErrorMessage(21, count, errors);
        popup.first.AssignText(errorText);
        if (accountCreationFlow)
        {
            EclipseGame::Get()->GetOnlineFeatures()->CancelLogin();
            tosAcceptanceSent = false;
        }
        goto display;
    default:
        errorText = EclipseGame::Get()->GetOnlineFeatures()->GetErrorMessage(result, count, errors);
        popup.first.AssignText(errorText);
        show = true;
    display:
        popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUILogin.ErrorResult");
        if (show)
        {
            gui->ShowPopup(&popup);
        }
    }
}

// FUNCTION: 0x0061B830 MessageRegistry::RegisterHandler<GUI::GUILogin,DoLoginMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061B8B0 MessageRegistry::RegisterHandler<GUI::GUILogin,DoLogoutMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061B930 MessageRegistry::RegisterHandler<GUI::GUILogin,DoCancelLoginMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061B9B0 MessageRegistry::RegisterHandler<GUI::GUILogin,ErrorResultMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061BA30 MessageRegistry::RegisterHandler<GUI::GUILogin,BeginAccountCreationFlowMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061BAB0 MessageRegistry::RegisterHandler<GUI::GUILogin,UpdateCountrySelectionMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061BB30 MessageRegistry::RegisterHandler<GUI::GUILogin,UpdateLanguageSelectionMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061BBB0 MessageRegistry::RegisterHandler<GUI::GUILogin,AcceptTOSMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061BC30 MessageRegistry::RegisterHandler<GUI::GUILogin,HandleOptionChangesMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061BCB0 MessageRegistry::RegisterHandler<GUI::GUILogin,SetForwardingIdMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061C090 MessageRegistry::RegisterHandler<GUI::GUILogin,DoCreateAccountMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061E3F0 MessageRegistry::RegisterHandler<GUI::GUILogin,CancelAccountCreationMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061E470 MessageRegistry::RegisterHandler<GUI::GUILogin,ViewTOSMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061E4F0 MessageRegistry::RegisterHandler<GUI::GUILogin,CancelTOSMessage,{GUI::GUILogin::HandleMessage,0}>

// FUNCTION: 0x0061E850
void GUI::GUILogin::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, DoLoginMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, DoLogoutMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, DoCancelLoginMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, ErrorResultMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUILogin, BeginAccountCreationFlowMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUILogin, UpdateCountrySelectionMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUILogin, UpdateLanguageSelectionMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, DoCreateAccountMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUILogin, CancelAccountCreationMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, ViewTOSMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, CancelTOSMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, AcceptTOSMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, HandleOptionChangesMessage, &GUI::GUILogin::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUILogin, SetForwardingIdMessage, &GUI::GUILogin::HandleMessage>();
}

// The executable leaves the return value unspecified.

// FUNCTION: 0x0061E900
void GUI::GUILogin::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUILogin::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x0061E950
GUI::GUILogin::GUILogin()
    : GUIScene(L"Login", L"login", 6, 0, 0x20), countryList(ECBase::ECDynArray<GUIISOEntry *>(0)),
      languageList(ECBase::ECDynArray<GUIISOEntry *>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILogin", this);

    AddNamedMember(L"LoginTitle", &loginTitle);
    AddNamedMember(L"LoginDescription", &loginDescription);
    AddNamedMember(L"Email", &email);
    AddNamedMember(L"Password", &password);
    AddNamedMember(L"Password2", &password2);
    AddNamedMember(L"DOBDay", &dobDay);
    AddNamedMember(L"DOBMonth", &dobMonth);
    AddNamedMember(L"DOBYear", &dobYear);
    AddNamedMember(L"Language", &language);
    AddNamedMember(L"CountryIndex", &countryIndex);
    AddNamedMember(L"LanguageIndex", &languageIndex);
    AddNamedMember(L"LocaleLanguageIndex", &localeLanguageIndex);
    AddNamedMember(L"BWContact", &bwContact);
    AddNamedMember(L"Contact", &contact);
    AddNamedMember(L"TOSText", &tosText);
    AddNamedMember(L"TOSAgree", &tosAgree);
    AddNamedMember(L"TOSRead", &tosRead);
    AddNamedMember(L"TOSLoaded", &tosLoaded);
    AddNamedMember(L"CustomLanguageSelected", &customLanguageSelected);
    AddNamedMember(L"LoginReason", &loginReason);
    AddNamedMember(L"CountryList", &countryList);
    AddNamedMember(L"LanguageList", &languageList);
    AddNamedMember(L"ForwardingPurchaseId", &forwardingPurchaseId);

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

    forwardingPurchaseId.Set(L"");
    accountCreationFlow = false;
    tosAcceptanceSent = false;
    flag30a = 0;
    loginDescription.Set(L"");
    countryIndex.Set(0);
    languageIndex.Set(0);
    localeLanguageIndex.Set(0);
    tosLoaded.Set(false);
    customLanguageSelected.Set(false);
    bwContact.Set(true);
}

// FUNCTION: 0x00AD68B0 `DoLoginMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD68C0 `DoLogoutMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD68D0 `DoCancelLoginMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD68E0 `BeginAccountCreationFlowMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD68F0 `DoCreateAccountMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6900 `CancelAccountCreationMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6910 `ViewTOSMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6920 `CancelTOSMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6930 `AcceptTOSMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6940 `UpdateCountrySelectionMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6950 `UpdateLanguageSelectionMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6960 `ErrorResultMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6970 `HandleOptionChangesMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6980 `SetForwardingIdMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
