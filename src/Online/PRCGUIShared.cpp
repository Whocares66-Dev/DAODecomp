// The original translation unit of the object 0x004B24A0..0x004B50F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/OnlinePCH.h"
#include "Math/MathEpsilon.h"
#include <limits>

// File-scope math constants in .rdata (0x00AEE570..0x00AEE57B).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kPrcGuiSharedEpsilon = 0.000001f; // 0x00AEE570
extern const float kPrcGuiSharedPi = 3.1415927f;     // 0x00AEE574
extern const float kPrcGuiSharedZero = 0.0f;         // 0x00AEE578

#include "PRCGUIShared.h"
#include "AddInsManager.h"
#include "Gff4/FlatFile.h"
#include "BuyDownloadMessage.h"
#include "CClientExoApp.h"
#include "ContentManager.h"
#include "DisplayInformationDialogMessage.h"
#include "EclipseGame.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUILogin.h"
#include "InstallContentMessage.h"
#include "MessageRegistry.h"
#include "Messages/DataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "OfferManager.h"
#include "PopupData.h"
#include "OnlineFeatures.h"
#include "OpenTechnicalHelpMessage.h"
#include "RefreshBalanceAndEntitlementsMessage.h"
#include "RetryDownloadOrInstallMessage.h"
#include "SetAddInSeenMessage.h"
#include "SetOfferSeenMessage.h"
#include "SmartData/TokenManager.h"
#include "UpdateGameMessage.h"

Messages::ClassInfo PRCGUIShared::s_classInfo = {-1, 0};

extern CClientExoApp *g_clientExoApp;

bool __fastcall OpenWebPage(OnlineFeatures *self, ECBase::ECString url); // 0x004796B0

static __forceinline void ShowInformationDialog(PRCGUIShared *context, unsigned int stringId)
{
    context->ShowDialogBoxOk(stringId);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

#define REGISTER_PRC_HANDLER(Handler, registry, guard, info)                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        Handler *handler = new Handler;                                                                                \
        if (((guard) & 1) == 0)                                                                                        \
        {                                                                                                              \
            (guard) |= 1;                                                                                              \
            (info).parent = &Messages::Message::s_classInfo;                                                           \
        }                                                                                                              \
        (registry)->Register(PRCGUIShared::StaticClassInfo(), &(info), handler);                                       \
    } while (0)

Messages::ClassInfo GUI::DialogBoxClosedMessage::s_classInfo = {-1, 0};
unsigned int GUI::DialogBoxClosedMessage::GetType::s_guard;

Messages::ClassInfo RefreshBalanceAndEntitlementsMessage::s_classInfo = {-1, 0};
unsigned int RefreshBalanceAndEntitlementsMessage::GetType::s_guard;

Messages::ClassInfo OpenTechnicalHelpMessage::s_classInfo = {-1, 0};
unsigned int OpenTechnicalHelpMessage::GetType::s_guard;

Messages::ClassInfo BuyDownloadMessage::s_classInfo = {-1, 0};
unsigned int BuyDownloadMessage::GetType::s_guard;

Messages::ClassInfo InstallContentMessage::s_classInfo = {-1, 0};
unsigned int InstallContentMessage::GetType::s_guard;

Messages::ClassInfo DisplayInformationDialogMessage::s_classInfo = {-1, 0};
unsigned int DisplayInformationDialogMessage::GetType::s_guard;

Messages::ClassInfo RetryDownloadOrInstallMessage::s_classInfo = {-1, 0};
unsigned int RetryDownloadOrInstallMessage::GetType::s_guard;

Messages::ClassInfo SetOfferSeenMessage::s_classInfo = {-1, 0};
unsigned int SetOfferSeenMessage::GetType::s_guard;

Messages::ClassInfo SetAddInSeenMessage::s_classInfo = {-1, 0};
unsigned int SetAddInSeenMessage::GetType::s_guard;

Messages::ClassInfo UpdateGameMessage::s_classInfo = {-1, 0};
unsigned int UpdateGameMessage::GetType::s_guard;

// FUNCTION: 0x004B24A0
void *GUI::DialogBoxClosedMessage::GetType()
{
    if ((GUI::DialogBoxClosedMessage::GetType::s_guard & 1) == 0)
    {
        GUI::DialogBoxClosedMessage::GetType::s_guard = GUI::DialogBoxClosedMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x004B24D0
void GUI::DialogBoxClosedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x004B24F0
void *RefreshBalanceAndEntitlementsMessage::GetType()
{
    if ((RefreshBalanceAndEntitlementsMessage::GetType::s_guard & 1) == 0)
    {
        RefreshBalanceAndEntitlementsMessage::GetType::s_guard =
            RefreshBalanceAndEntitlementsMessage::GetType::s_guard | 1;
        RefreshBalanceAndEntitlementsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &RefreshBalanceAndEntitlementsMessage::s_classInfo;
}

// FUNCTION: 0x004B2520
void RefreshBalanceAndEntitlementsMessage::InitType()
{
    if ((RefreshBalanceAndEntitlementsMessage::GetType::s_guard & 1) == 0)
    {
        RefreshBalanceAndEntitlementsMessage::GetType::s_guard =
            RefreshBalanceAndEntitlementsMessage::GetType::s_guard | 1;
        RefreshBalanceAndEntitlementsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x004B2540
void *OpenTechnicalHelpMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x004B2570
void OpenTechnicalHelpMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x004B2590
BuyDownloadMessage::BuyDownloadMessage()
{
}

// FUNCTION: 0x004B25F0
void *BuyDownloadMessage::GetType()
{
    if ((BuyDownloadMessage::GetType::s_guard & 1) == 0)
    {
        BuyDownloadMessage::GetType::s_guard = BuyDownloadMessage::GetType::s_guard | 1;
        BuyDownloadMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &BuyDownloadMessage::s_classInfo;
}

// FUNCTION: 0x004B2620
void BuyDownloadMessage::InitType()
{
    if ((BuyDownloadMessage::GetType::s_guard & 1) == 0)
    {
        BuyDownloadMessage::GetType::s_guard = BuyDownloadMessage::GetType::s_guard | 1;
        BuyDownloadMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x004B2640
BuyDownloadMessage::BuyDownloadMessage(const BuyDownloadMessage &other) : Messages::Message(other), name(other.name)
{
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void BuyDownloadMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

// FUNCTION: 0x004B26B0
void *InstallContentMessage::GetType()
{
    if ((InstallContentMessage::GetType::s_guard & 1) == 0)
    {
        InstallContentMessage::GetType::s_guard = InstallContentMessage::GetType::s_guard | 1;
        InstallContentMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &InstallContentMessage::s_classInfo;
}

// FUNCTION: 0x004B26E0
void InstallContentMessage::InitType()
{
    if ((InstallContentMessage::GetType::s_guard & 1) == 0)
    {
        InstallContentMessage::GetType::s_guard = InstallContentMessage::GetType::s_guard | 1;
        InstallContentMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// the exe folds this body with 0x00774030
void InstallContentMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}

// FUNCTION: 0x004B2700
void *DisplayInformationDialogMessage::GetType()
{
    if ((DisplayInformationDialogMessage::GetType::s_guard & 1) == 0)
    {
        DisplayInformationDialogMessage::GetType::s_guard |= 1;
        DisplayInformationDialogMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &DisplayInformationDialogMessage::s_classInfo;
}

// FUNCTION: 0x004B2730
void DisplayInformationDialogMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void DisplayInformationDialogMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&dialogId);
}

// FUNCTION: 0x004B2750
void *RetryDownloadOrInstallMessage::GetType()
{
    if ((RetryDownloadOrInstallMessage::GetType::s_guard & 1) == 0)
    {
        RetryDownloadOrInstallMessage::GetType::s_guard = RetryDownloadOrInstallMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x004B2780
void RetryDownloadOrInstallMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void RetryDownloadOrInstallMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&downloadIndex);
}

// FUNCTION: 0x004B27A0
void *SetOfferSeenMessage::GetType()
{
    if ((SetOfferSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetOfferSeenMessage::GetType::s_guard = SetOfferSeenMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x004B27D0
void SetOfferSeenMessage::InitType()
{
    if ((SetOfferSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetOfferSeenMessage::GetType::s_guard = SetOfferSeenMessage::GetType::s_guard | 1;
        SetOfferSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SetOfferSeenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&offerIndex);
}

// FUNCTION: 0x004B27F0
void *SetAddInSeenMessage::GetType()
{
    if ((SetAddInSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetAddInSeenMessage::GetType::s_guard = SetAddInSeenMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x004B2820
void SetAddInSeenMessage::InitType()
{
    if ((SetAddInSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetAddInSeenMessage::GetType::s_guard = SetAddInSeenMessage::GetType::s_guard | 1;
        SetAddInSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SetAddInSeenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&addInIndex);
}

// FUNCTION: 0x004B2840
void *UpdateGameMessage::GetType()
{
    if ((UpdateGameMessage::GetType::s_guard & 1) == 0)
    {
        UpdateGameMessage::GetType::s_guard |= 1;
        UpdateGameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &UpdateGameMessage::s_classInfo;
}

// FUNCTION: 0x004B2870
void UpdateGameMessage::InitType()
{
    if ((UpdateGameMessage::GetType::s_guard & 1) == 0)
    {
        UpdateGameMessage::GetType::s_guard |= 1;
        UpdateGameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x004B2890
// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass 0x004B4E30.
inline __declspec(noinline) Messages::ClassInfo *PRCGUIShared::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// FUNCTION: 0x004B28F0
PRCGUIShared::~PRCGUIShared()
{
}

// FUNCTION: 0x004B2910
Messages::ClassInfo *PRCGUIShared::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x004B2920
bool PRCGUIShared::HandleMessage_RefreshBalanceAndEntitlementsMessage(const RefreshBalanceAndEntitlementsMessage &)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *of = EclipseGame::Get()->GetOnlineFeatures();
        if (of->isLoggedIn != 0)
        {
            of = EclipseGame::Get()->GetOnlineFeatures();
            ContentManager *content = of->contentManager;
            if (content != 0)
            {
                OnlineFeatures::RequestWalletBalance(content);
            }
            of = EclipseGame::Get()->GetOnlineFeatures();
            DADM *d = &of->dadm;
            if (d != 0)
            {
                d->RequestEntitlementRefresh();
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x004B2980
bool PRCGUIShared::HandleMessage_UpdateGameMessage(const UpdateGameMessage &)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *sys = g_clientExoApp->guiSystem;
        if (sys != 0)
        {
            GUI::DialogBoxClosedMessage msg;
            Messages::Send(&msg, sys);
        }
    }
    return true;
}

// FUNCTION: 0x004B2A10
bool PRCGUIShared::HandleMessage_InstallContentMessage(const InstallContentMessage &message)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *guiSystem = g_clientExoApp->guiSystem;
        if (guiSystem != 0)
        {
            GUI::DialogBoxClosedMessage msg;
            Messages::Send(&msg, guiSystem);
            if (message.flag4 != 0)
            {
                if (EclipseGame::Get() != 0)
                {
                    EclipseGame *game = EclipseGame::Get();
                    OnlineFeatures *of = game->GetOnlineFeatures();
                    if (&of->dadm != 0)
                    {
                        of->dadm.ApplyPendingInstall();
                    }
                }
            }
            else
            {
                flag58 = 0;
            }
        }
    }
    return true;
}

// FUNCTION: 0x004B2AD0
bool PRCGUIShared::HandleMessage_OpenTechnicalHelpMessage(const OpenTechnicalHelpMessage &)
{
    if (g_clientExoApp != 0)
    {
        if (EclipseGame::Get() != 0)
        {
            ECBase::ECString url(*LocString(0x6150a).GetText());
            OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), url);
            IGUISystem *guiSystem = g_clientExoApp->guiSystem;
            if (guiSystem != 0)
            {
                GUI::DialogBoxClosedMessage msg;
                Messages::Send(&msg, guiSystem);
            }
        }
    }
    return true;
}

// FUNCTION: 0x004B2C00
void PRCGUIShared::ShowDialogBoxOk(unsigned int stringId)
{
    PopupData popup;
    popup.first.SetStringId(stringId);
    *(volatile char *)&popup.showInputBox = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    popup.slots[0].Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        gui->ShowPopup(&popup);
    }
}

// From src/Online/0x004B2CE0_ContentManager_ShowInstallContentPopup.cpp
// FUNCTION: 0x004B2CE0
bool PRCGUIShared::ShowInstallContentPopup()
{
    bool result = true;
    if (flag58 == 0)
    {
        PopupData popup;
        popup.first.SetStringId(0x6033e);
        *(char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x61511);
        popup.slots[0].Assign(L"PRCGUIShared.InstallContent 1");
        popup.locs28[1].SetStringId(0x61554);
        popup.slots[1].Assign(L"PRCGUIShared.InstallContent 0");
        if (g_clientExoApp != 0)
        {
            GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
            if (gui != 0)
            {
                result = gui->ShowPopup(&popup);
                flag58 = 1;
            }
        }
    }
    return result;
}

// FUNCTION: 0x004B2DF0
void __fastcall DADM::ShowDownloadFailedPopup(PRCGUIShared *)
{
    PopupData popup;

    popup.first.SetStringId(0x61484);
    *(volatile char *)&popup.showInputBox = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    ((ECBase::ECString &)popup.slots[0]).Assign(L"PRCGUIShared.OpenTechnicalHelp");
    popup.locs28[1].SetStringId(0x4f76c);
    ((ECBase::ECString &)popup.slots[1]).Assign(L"GUI.DialogBoxClosed");
    if (g_clientExoApp != 0)
    {
        GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
        if (gui != 0)
        {
            gui->ShowPopup(&popup);
        }
    }
}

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

// From src/GUI/0x004B3330_GUI_DialogBoxClosedMessage_Clone.cpp
// FUNCTION: 0x004B3330
void *GUI::DialogBoxClosedMessage::Clone()
{
    DialogBoxClosedMessage *p = new DialogBoxClosedMessage(*this);
    return p;
}

// From src/GUI/0x004B33A0_GUI_DialogBoxClosedMessage_GetName.cpp
// FUNCTION: 0x004B33A0
void *GUI::DialogBoxClosedMessage::GetName()
{
    static ECBase::ECString s_name(L"DialogBoxClosedMessage");
    return &s_name;
}

// From src/Messaging/0x004B3410_RefreshBalanceAndEntitlementsMessage_Clone.cpp
// FUNCTION: 0x004B3410
void *RefreshBalanceAndEntitlementsMessage::Clone()
{
    RefreshBalanceAndEntitlementsMessage *p = new RefreshBalanceAndEntitlementsMessage(*this);
    return p;
}

// From
// src/Messaging/0x004B3480_RefreshBalanceAndEntitlementsMessage_GetName.cpp
// FUNCTION: 0x004B3480
void *RefreshBalanceAndEntitlementsMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshBalanceAndEntitlementsMessage");
    return &s_name;
}

// From src/Messaging/0x004B34F0_OpenTechnicalHelpMessage_Clone.cpp
// FUNCTION: 0x004B34F0
void *OpenTechnicalHelpMessage::Clone()
{
    return new OpenTechnicalHelpMessage(*this);
}

// From src/Messaging/0x004B3560_OpenTechnicalHelpMessage_GetName.cpp
// FUNCTION: 0x004B3560
void *OpenTechnicalHelpMessage::GetName()
{
    static ECBase::ECString s_name(L"OpenTechnicalHelpMessage");
    return &s_name;
}

// From src/Messaging/0x004B35D0_BuyDownloadMessage_Clone.cpp
// FUNCTION: 0x004B35D0
void *BuyDownloadMessage::Clone()
{
    return new BuyDownloadMessage(*this);
}

// From src/Messaging/0x004B3640_BuyDownloadMessage_GetName.cpp
// FUNCTION: 0x004B3640
void *BuyDownloadMessage::GetName()
{
    static ECBase::ECString s_name(L"BuyDownloadMessage");
    return &s_name;
}

// From src/Messaging/0x004B36B0_InstallContentMessage_Clone.cpp
// FUNCTION: 0x004B36B0
void *InstallContentMessage::Clone()
{
    return new InstallContentMessage(*this);
}

// From src/Messaging/0x004B3720_InstallContentMessage_GetName.cpp
// FUNCTION: 0x004B3720
void *InstallContentMessage::GetName()
{
    static ECBase::ECString s_name(L"InstallContentMessage");
    return (void *)&s_name;
}

// From src/Messaging/0x004B3790_DisplayInformationDialogMessage_Clone.cpp
// FUNCTION: 0x004B3790
void *DisplayInformationDialogMessage::Clone()
{
    return new DisplayInformationDialogMessage(*this);
}

// From src/Messaging/0x004B3800_DisplayInformationDialogMessage_GetName.cpp
// FUNCTION: 0x004B3800
void *DisplayInformationDialogMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayInformationDialogMessage");
    return &s_name;
}

// From src/Messaging/0x004B3870_RetryDownloadOrInstallMessage_Clone.cpp
// FUNCTION: 0x004B3870
void *RetryDownloadOrInstallMessage::Clone()
{
    return new RetryDownloadOrInstallMessage(*this);
}

// From src/Messaging/0x004B38E0_RetryDownloadOrInstallMessage_GetName.cpp
// FUNCTION: 0x004B38E0
void *RetryDownloadOrInstallMessage::GetName()
{
    static ECBase::ECString s_name(L"RetryDownloadOrInstallMessage");
    return &s_name;
}

// From src/Messaging/0x004B3950_SetOfferSeenMessage_Clone.cpp
// FUNCTION: 0x004B3950
void *SetOfferSeenMessage::Clone()
{
    return new SetOfferSeenMessage(*this);
}

// From src/Messaging/0x004B39C0_SetOfferSeenMessage_GetName.cpp
// FUNCTION: 0x004B39C0
void *SetOfferSeenMessage::GetName()
{
    static ECBase::ECString s_name(L"SetOfferSeenMessage");
    return &s_name;
}

// From src/Messaging/0x004B3A30_SetAddInSeenMessage_Clone.cpp
// FUNCTION: 0x004B3A30
void *SetAddInSeenMessage::Clone()
{
    return new SetAddInSeenMessage(*this);
}

// From src/Messaging/0x004B3AA0_SetAddInSeenMessage_GetName.cpp
// FUNCTION: 0x004B3AA0
void *SetAddInSeenMessage::GetName()
{
    static ECBase::ECString s_name(L"SetAddInSeenMessage");
    return &s_name;
}

// From src/Messaging/0x004B3B10_UpdateGameMessage_Clone.cpp
// FUNCTION: 0x004B3B10
void *UpdateGameMessage::Clone()
{
    return new UpdateGameMessage(*this);
}

// From src/Messaging/0x004B3B80_UpdateGameMessage_GetName.cpp
// FUNCTION: 0x004B3B80
void *UpdateGameMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateGameMessage");
    return &s_name;
}

// FUNCTION: 0x004B3BF0
SmartData::SmartObject *PRCGUIShared::Clone()
{
    return new PRCGUIShared(*this);
}

// FUNCTION: 0x004B3C90
bool PRCGUIShared::HandleMessage_DisplayInformationDialogMessage(const DisplayInformationDialogMessage &message)
{
    ShowInformationDialog(this, message.dialogId);
    return true;
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, RefreshBalanceAndEntitlementsMessage,
                                                        &PRCGUIShared::HandleMessage>
    RefreshBalanceAndEntitlementsHandler;

template <> inline RefreshBalanceAndEntitlementsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_RefreshBalanceAndEntitlementsMessage);
}

// FUNCTION: 0x004B3CB0
void __fastcall PRCGUIShared::RegisterHandler_RefreshBalanceAndEntitlementsMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(RefreshBalanceAndEntitlementsHandler, registry,
                         RefreshBalanceAndEntitlementsMessage::GetType::s_guard,
                         RefreshBalanceAndEntitlementsMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, InstallContentMessage,
                                                        &PRCGUIShared::HandleMessage>
    InstallContentHandler;

template <> inline InstallContentHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_InstallContentMessage);
}

// FUNCTION: 0x004B3D10
void __fastcall PRCGUIShared::RegisterHandler_InstallContentMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(InstallContentHandler, registry, InstallContentMessage::GetType::s_guard,
                         InstallContentMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, DisplayInformationDialogMessage,
                                                        &PRCGUIShared::HandleMessage>
    DisplayInformationDialogHandler;

template <> inline DisplayInformationDialogHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_DisplayInformationDialogMessage);
}

// FUNCTION: 0x004B3D70
void __fastcall PRCGUIShared::RegisterHandler_DisplayInformationDialogMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(DisplayInformationDialogHandler, registry, DisplayInformationDialogMessage::GetType::s_guard,
                         DisplayInformationDialogMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, OpenTechnicalHelpMessage,
                                                        &PRCGUIShared::HandleMessage>
    OpenTechnicalHelpHandler;

template <> inline OpenTechnicalHelpHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_OpenTechnicalHelpMessage);
}

// FUNCTION: 0x004B3DD0
void __fastcall PRCGUIShared::RegisterHandler_OpenTechnicalHelpMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(OpenTechnicalHelpHandler, registry, OpenTechnicalHelpMessage::GetType::s_guard,
                         OpenTechnicalHelpMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, UpdateGameMessage, &PRCGUIShared::HandleMessage>
    UpdateGameHandler;

template <> inline UpdateGameHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_UpdateGameMessage);
}

// FUNCTION: 0x004B3E30
void __fastcall PRCGUIShared::RegisterHandler_UpdateGameMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(UpdateGameHandler, registry, UpdateGameMessage::GetType::s_guard,
                         UpdateGameMessage::s_classInfo);
}

// FUNCTION: 0x004B3E90
bool PRCGUIShared::HandleMessage_RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *of = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *cm = of->contentManager;
        if (cm != 0)
        {
            ECBase::ECDynArray<PRCDownloadingContent *> *downloads = cm->field_0xA4.GetValueAddress();
            int count = downloads->InlineSize();
            if (message.downloadIndex >= 0 && message.downloadIndex < count)
            {
                int requestId = (*static_cast<PRCDownloadingContent **>(
                                     downloads->At(static_cast<unsigned int>(message.downloadIndex))))
                                    ->a0d0.Get();
                int status = (*static_cast<PRCDownloadingContent **>(
                                  downloads->At(static_cast<unsigned int>(message.downloadIndex))))
                                 ->a108.Get();
                if (requestId != -1)
                {
                    OnlineFeatures *of2 = EclipseGame::Get()->GetOnlineFeatures();
                    DADM *dadm = &of2->dadm;
                    if (dadm != 0)
                    {
                        switch (status)
                        {
                        case 6:
                        case 13:
                            dadm->RetryInstall(requestId);
                            break;
                        case 1:
                        case 10:
                            dadm->RetryDownload(requestId);
                            break;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, RetryDownloadOrInstallMessage,
                                                        &PRCGUIShared::HandleMessage>
    RetryDownloadOrInstallHandler;

template <> inline RetryDownloadOrInstallHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_RetryDownloadOrInstallMessage);
}

// FUNCTION: 0x004B3F90
void __fastcall PRCGUIShared::RegisterHandler_RetryDownloadOrInstallMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(RetryDownloadOrInstallHandler, registry, RetryDownloadOrInstallMessage::GetType::s_guard,
                         RetryDownloadOrInstallMessage::s_classInfo);
}

// FUNCTION: 0x004B3FF0
bool PRCGUIShared::HandleMessage_SetOfferSeenMessage(const SetOfferSeenMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        OfferManager *offerManager = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
        ContentManager *content = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        ECBase::ECString name(L"");
        if (content != 0)
        {
            ECBase::ECDynArray<PRCOffer *> offers(*content->field_0xC0.GetValueAddress());
            if (offers.InlineSize() > static_cast<unsigned int>(message.offerIndex))
            {
                (*static_cast<PRCOffer **>(offers.At(message.offerIndex)))->a78.Set(true);
                name = *(*static_cast<PRCOffer **>(offers.At(message.offerIndex)))->a0D0.GetValueAddress();
            }
            content->field_0xC0.NotifyObservers();
        }
        if (offerManager != 0 && name.size() != 0)
        {
            ECBase::ECDynArray<AddInItem> *items = offerManager->GetAddInItems();
            if (items != 0)
            {
                int count = items->GetCount();
                for (int i = 0; i < count; ++i)
                {
                    if (static_cast<AddInItem *>(items->At(i))->w38 == name)
                    {
                        static_cast<AddInItem *>(items->At(i))->hasBeenSeen = 1;
                        break;
                    }
                }
            }
        }
    }
    return true;
}

// FUNCTION: 0x004B4190
bool PRCGUIShared::HandleMessage_SetAddInSeenMessage(const SetAddInSeenMessage &message)
{
    const SetAddInSeenMessage *request = &message;
    if (EclipseGame::Get() != 0 && EclipseGame::Get() != 0)
    {
        AddInsManager *manager = EclipseGame::Get()->GetAddInManager();
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *content = online->contentManager;
        ECBase::ECString name(L"");
        if (content != 0)
        {
            AttrInstalled &installed = content->field_0x88;
            ECBase::ECDynArray<PRCInstalledContent *> entries(*installed.GetValueAddress());
            if (entries.InlineSize() > static_cast<unsigned int>(request->addInIndex))
            {
                if (!(*static_cast<PRCInstalledContent **>(entries.At(request->addInIndex)))->a78.Get())
                {
                    content->MarkStatusDirty();
                }
                (*static_cast<PRCInstalledContent **>(entries.At(request->addInIndex)))->a78.Set(true);
                name = *(*static_cast<PRCInstalledContent **>(entries.At(request->addInIndex)))
                            ->microContentId.GetValueAddress();
                installed.NotifyObservers();
            }
        }
        int count = manager->InlineSize();
        for (int i = 0; i < count; ++i)
        {
            if (manager->GetOrDefault(i)->w1c == name)
            {
                manager->GetOrDefault(i)->b174 = 1;
                break;
            }
        }
    }
    return true;
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, SetOfferSeenMessage, &PRCGUIShared::HandleMessage>
    SetOfferSeenHandler;

template <> inline SetOfferSeenHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_SetOfferSeenMessage);
}

// FUNCTION: 0x004B43C0
void __fastcall PRCGUIShared::RegisterHandler_SetOfferSeenMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(SetOfferSeenHandler, registry, SetOfferSeenMessage::GetType::s_guard,
                         SetOfferSeenMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, SetAddInSeenMessage, &PRCGUIShared::HandleMessage>
    SetAddInSeenHandler;

template <> inline SetAddInSeenHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_SetAddInSeenMessage);
}

// FUNCTION: 0x004B4420
void __fastcall PRCGUIShared::RegisterHandler_SetAddInSeenMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(SetAddInSeenHandler, registry, SetAddInSeenMessage::GetType::s_guard,
                         SetAddInSeenMessage::s_classInfo);
}

// FUNCTION: 0x004B4480
bool PRCGUIShared::HandleMessage_BuyDownloadMessage(const BuyDownloadMessage &message)
{
    bool result = false;
    if (EclipseGame::Get() != 0)
    {
        ContentManager *contentManager = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        if (contentManager != 0)
        {
            contentManager->SelectPurchaseOffer(const_cast<ECBase::ECString *>(&message.name));
            int status = contentManager->ValidatePurchase();
            int sceneId;
            PopupData popup;
            switch (status)
            {
            case 1:
                if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0)
                {
                    sceneId = 0x27;
                    OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
                    features->vec11C.push_back(sceneId);
                    GUI::GUILogin *login = static_cast<GUI::GUILogin *>(g_clientExoApp->guiSystem->Scene(0x27));
                    if (login != 0)
                    {
                        login->s2e0.Set(message.name);
                    }
                }
                break;
            case 6:
                ShowInformationDialog(this, 0x5c04e);
                break;
            case 3:
                ShowInformationDialog(this, 0x60ac8);
                break;
            case 8:
                ShowInformationDialog(this, 0x636e6);
                break;
            case 9:
                ShowInformationDialog(this, 0x636e7);
                break;
            case 4:
            case 10:
                ShowInformationDialog(this, 0x5cfe4);
                break;
            case 11:
                ShowInformationDialog(this, 0x6033e);
                break;
            case 5:
                ShowInformationDialog(this, 0x5cfe3);
                break;
            case 0:
                if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0)
                {
                    sceneId = 0x32;
                    OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
                    features->vec11C.push_back(sceneId);
                    result = true;
                }
                break;
            }
        }
    }
    return result;
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, BuyDownloadMessage, &PRCGUIShared::HandleMessage>
    BuyDownloadHandler;

template <> inline BuyDownloadHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PRCGUIShared::HandleMessage_BuyDownloadMessage);
}

// FUNCTION: 0x004B46A0
void __fastcall PRCGUIShared::RegisterHandler_BuyDownloadMessage(MessageRegistry *registry)
{
    REGISTER_PRC_HANDLER(BuyDownloadHandler, registry, BuyDownloadMessage::GetType::s_guard,
                         BuyDownloadMessage::s_classInfo);
}

// FUNCTION: 0x004B4700 MessageFactoryRegistry::RegisterText<RefreshBalanceAndEntitlementsMessage>

// FUNCTION: 0x004B47C0 MessageFactoryRegistry::RegisterText<BuyDownloadMessage>

// FUNCTION: 0x004B4880 MessageFactoryRegistry::RegisterText<InstallContentMessage>

// FUNCTION: 0x004B4940 MessageFactoryRegistry::RegisterText<DisplayInformationDialogMessage>

// FUNCTION: 0x004B4A00 MessageFactoryRegistry::RegisterText<RetryDownloadOrInstallMessage>

// FUNCTION: 0x004B4AC0 MessageFactoryRegistry::RegisterText<OpenTechnicalHelpMessage>

// FUNCTION: 0x004B4B80 MessageFactoryRegistry::RegisterText<SetOfferSeenMessage>

// FUNCTION: 0x004B4C40 MessageFactoryRegistry::RegisterText<SetAddInSeenMessage>

// FUNCTION: 0x004B4D00 MessageFactoryRegistry::RegisterText<UpdateGameMessage>

// FUNCTION: 0x004B4DC0
void PRCGUIShared::RegisterMessageHandlers()
{
    // The registration methods receive the registry in ECX.
    RegisterHandler_RefreshBalanceAndEntitlementsMessage(MessageRegistry::Get());
    RegisterHandler_BuyDownloadMessage(MessageRegistry::Get());
    RegisterHandler_InstallContentMessage(MessageRegistry::Get());
    RegisterHandler_DisplayInformationDialogMessage(MessageRegistry::Get());
    RegisterHandler_RetryDownloadOrInstallMessage(MessageRegistry::Get());
    RegisterHandler_OpenTechnicalHelpMessage(MessageRegistry::Get());
    RegisterHandler_SetOfferSeenMessage(MessageRegistry::Get());
    RegisterHandler_SetAddInSeenMessage(MessageRegistry::Get());
    RegisterHandler_UpdateGameMessage(MessageRegistry::Get());
}

// FUNCTION: 0x004B4E30
void PRCGUIShared::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        PRCGUIShared::RegisterMessageHandlers();
    }
}

static __forceinline void RegisterTokenObject(const ECBase::ECString &name, PRCGUIShared *object)
{
    SmartData::TokenManager::Get()->RegisterToken(name, object);
}

// FUNCTION: 0x004B4E50
PRCGUIShared::PRCGUIShared()
{
    RegisterTokenObject(L"PRCGUIShared", this);
    MessageFactoryRegistry::Get()->RegisterText<RefreshBalanceAndEntitlementsMessage>(
        L"RefreshBalanceAndEntitlementsMessage");
    MessageFactoryRegistry::Get()->RegisterText<BuyDownloadMessage>(L"BuyDownloadMessage");
    MessageFactoryRegistry::Get()->RegisterText<InstallContentMessage>(L"InstallContentMessage");
    MessageFactoryRegistry::Get()->RegisterText<DisplayInformationDialogMessage>(L"DisplayInformationDialogMessage");
    MessageFactoryRegistry::Get()->RegisterText<RetryDownloadOrInstallMessage>(L"RetryDownloadOrInstallMessage");
    MessageFactoryRegistry::Get()->RegisterText<OpenTechnicalHelpMessage>(L"OpenTechnicalHelpMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetOfferSeenMessage>(L"SetOfferSeenMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetAddInSeenMessage>(L"SetAddInSeenMessage");
    MessageFactoryRegistry::Get()->RegisterText<UpdateGameMessage>(L"UpdateGameMessage");
    if (StaticClassInfo()->id == -1)
    {
        this->SmartData::SmartObject::RegisterClass();
        this->PRCGUIShared::RegisterMessageHandlers();
    }
    flag58 = 0;
}

float DAT_00c2b570 = std::numeric_limits<float>::infinity();

double DAT_00c2b568 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACEBB0 `dynamic initializer for 'DAT_00c2b570''

// FUNCTION: 0x00ACEBC0 `dynamic initializer for 'DAT_00c2b568''
