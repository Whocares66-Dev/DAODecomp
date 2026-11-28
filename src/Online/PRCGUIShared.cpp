#include "PRCGUIShared.h"
#include "AddInsManager.h"
#include "BuyDownloadMessage.h"
#include "CClientExoApp.h"
#include "ContentManager.h"
#include "DisplayInformationDialogMessage.h"
#include "EclipseGame.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUILogin.h"
#include "IGUISystem.h"
#include "InstallContentMessage.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "OfferManager.h"
#include "PopupData.h"
#include "OnlineFeatures.h"
#include "OpenTechnicalHelpMessage.h"
#include "PRCDownloadingContent.h"
#include "PRCInstalledContent.h"
#include "PRCOffer.h"
#include "RefreshBalanceAndEntitlementsMessage.h"
#include "RetryDownloadOrInstallMessage.h"
#include "SetAddInSeenMessage.h"
#include "SetOfferSeenMessage.h"
#include "SmartData/TokenManager.h"
#include "UpdateGameMessage.h"

extern CClientExoApp *g_clientExoApp;

void __fastcall OpenWebPage(OnlineFeatures *features, ECBase::ECString url);

namespace GUI
{
void __stdcall ShowDialogBoxOk(unsigned int stringId);
}

template <> void *ECBase::ECDynArray<PRCDownloadingContent *>::At(unsigned int);
template <> void *ECBase::ECDynArray<PRCInstalledContent *>::At(unsigned int);
template <> inline ECBase::ECDynArray<PRCInstalledContent *>::~ECDynArray()
{
}
template <> void std::vector<PRCInstalledContent *>::_Tidy();
template <> void *ECBase::ECDynArray<PRCOffer *>::At(unsigned int);
template <> void *ECBase::ECDynArray<AddInItem>::At(unsigned int);
template <> ECBase::ECDynArray<PRCOffer *>::ECDynArray(const ECBase::ECDynArray<PRCOffer *> &);
template <> inline ECBase::ECDynArray<PRCOffer *>::~ECDynArray()
{
}
template <> void std::vector<PRCOffer *>::_Tidy();

static __forceinline void ShowInformationDialog(PRCGUIShared *context, unsigned int stringId)
{
    typedef void(__thiscall * ShowDialog)(PRCGUIShared *, unsigned int);
    reinterpret_cast<ShowDialog>(&GUI::ShowDialogBoxOk)(context, stringId);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern int DAT_00C2B418;
extern char DAT_00BF3FB4[];

template <class Handler, class Guard, class Info>
static __forceinline void RegisterPRCHandler(MessageRegistry *registry, Guard &guard, Info &info)
{
    Handler *handler = new Handler;
    if ((guard & 1) == 0)
    {
        guard |= 1;
        info.parent = &Messages::Message::s_classInfo;
    }
    registry->Register(reinterpret_cast<unsigned int *>(PRCGUIShared::StaticClassInfo()),
                       reinterpret_cast<unsigned int *>(&info), reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x004B2890
DAO_IMPLEMENT_CLASS_INFO(PRCGUIShared, SmartData::SmartObject::StaticClassInfo())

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
                typedef void(__fastcall * RequestBalance)(ContentManager *);
                reinterpret_cast<RequestBalance>(&OnlineFeatures::RequestWalletBalance)(content);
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
                        of->dadm.RestartToInstall();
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

namespace GUI
{
// FUNCTION: 0x004B2C00
void __stdcall ShowDialogBoxOk(unsigned int stringId)
{
    PopupData popup;
    popup.first.SetStringId(stringId);
    *(volatile char *)&popup.pad138 = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    popup.slots[0].Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        gui->ShowPopup(&popup);
    }
}
} // namespace GUI

// FUNCTION: 0x004B3BF0
SmartData::SmartObject *PRCGUIShared::Clone()
{
    return new PRCGUIShared(*this);
}

// FUNCTION: 0x004B3C90
bool PRCGUIShared::HandleMessage_DisplayInformationDialogMessage(const DisplayInformationDialogMessage &message)
{
    ShowInformationDialog(this, message.field4);
    return true;
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, RefreshBalanceAndEntitlementsMessage,
                                                        &PRCGUIShared::HandleMessage>
    RefreshBalanceAndEntitlementsHandler;

template <> inline RefreshBalanceAndEntitlementsHandler::MemberFunctionMessageHandler()
{
    typedef bool (PRCGUIShared::*Callback)(const RefreshBalanceAndEntitlementsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_RefreshBalanceAndEntitlementsMessage;
}

// FUNCTION: 0x004B3CB0
void PRCGUIShared::RegisterHandler_RefreshBalanceAndEntitlementsMessage()
{
    RegisterPRCHandler<RefreshBalanceAndEntitlementsHandler>(reinterpret_cast<MessageRegistry *>(this),
                                                             RefreshBalanceAndEntitlementsMessage::GetType::s_guard,
                                                             RefreshBalanceAndEntitlementsMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, InstallContentMessage,
                                                        &PRCGUIShared::HandleMessage>
    InstallContentHandler;

template <> inline InstallContentHandler::MemberFunctionMessageHandler()
{
    typedef bool (PRCGUIShared::*Callback)(const InstallContentMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_InstallContentMessage;
}

// FUNCTION: 0x004B3D10
void PRCGUIShared::RegisterHandler_InstallContentMessage()
{
    RegisterPRCHandler<InstallContentHandler>(reinterpret_cast<MessageRegistry *>(this),
                                              InstallContentMessage::GetType::s_guard,
                                              InstallContentMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, DisplayInformationDialogMessage,
                                                        &PRCGUIShared::HandleMessage>
    DisplayInformationDialogHandler;

template <> inline DisplayInformationDialogHandler::MemberFunctionMessageHandler()
{
    typedef bool (PRCGUIShared::*Callback)(const DisplayInformationDialogMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_DisplayInformationDialogMessage;
}

// FUNCTION: 0x004B3D70
void PRCGUIShared::RegisterHandler_DisplayInformationDialogMessage()
{
    RegisterPRCHandler<DisplayInformationDialogHandler>(reinterpret_cast<MessageRegistry *>(this),
                                                        DisplayInformationDialogMessage::GetType::s_guard,
                                                        DisplayInformationDialogMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, OpenTechnicalHelpMessage,
                                                        &PRCGUIShared::HandleMessage>
    OpenTechnicalHelpHandler;

template <> inline OpenTechnicalHelpHandler::MemberFunctionMessageHandler()
{
    typedef bool (PRCGUIShared::*Callback)(const OpenTechnicalHelpMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_OpenTechnicalHelpMessage;
}

// FUNCTION: 0x004B3DD0
void PRCGUIShared::RegisterHandler_OpenTechnicalHelpMessage()
{
    RegisterPRCHandler<OpenTechnicalHelpHandler>(reinterpret_cast<MessageRegistry *>(this),
                                                 OpenTechnicalHelpMessage::GetType::s_guard,
                                                 OpenTechnicalHelpMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, UpdateGameMessage, &PRCGUIShared::HandleMessage>
    UpdateGameHandler;

template <> inline UpdateGameHandler::MemberFunctionMessageHandler()
{
    typedef bool (PRCGUIShared::*Callback)(const UpdateGameMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_UpdateGameMessage;
}

// FUNCTION: 0x004B3E30
void PRCGUIShared::RegisterHandler_UpdateGameMessage()
{
    RegisterPRCHandler<UpdateGameHandler>(reinterpret_cast<MessageRegistry *>(this), DAT_00C2B418,
                                          *reinterpret_cast<Messages::ClassInfo *>(DAT_00BF3FB4));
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
    typedef bool (PRCGUIShared::*Callback)(const RetryDownloadOrInstallMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_RetryDownloadOrInstallMessage;
}

// FUNCTION: 0x004B3F90
void PRCGUIShared::RegisterHandler_RetryDownloadOrInstallMessage()
{
    RegisterPRCHandler<RetryDownloadOrInstallHandler>(reinterpret_cast<MessageRegistry *>(this),
                                                      RetryDownloadOrInstallMessage::GetType::s_guard,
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
            if (offers.InlineSize() > static_cast<unsigned int>(message.field4))
            {
                (*static_cast<PRCOffer **>(offers.At(message.field4)))->a78.Set(true);
                name = *(*static_cast<PRCOffer **>(offers.At(message.field4)))->a0D0.GetValueAddress();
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

// 0x00401F30 is the alternate entry point for EclipseGame::Get.
EclipseGame *FUN_00401F30();

// FUNCTION: 0x004B4190
bool PRCGUIShared::HandleMessage_SetAddInSeenMessage(const SetAddInSeenMessage &message)
{
    const SetAddInSeenMessage *request = &message;
    if (EclipseGame::Get() != 0 && FUN_00401F30() != 0)
    {
        AddInsManager *manager = EclipseGame::Get()->GetAddInManager();
        OnlineFeatures *online = FUN_00401F30()->GetOnlineFeatures();
        ContentManager *content = online->contentManager;
        ECBase::ECString name(L"");
        if (content != 0)
        {
            AttrInstalled &installed = content->field_0x88;
            ECBase::ECDynArray<PRCInstalledContent *> entries(*installed.GetValueAddress());
            if (entries.InlineSize() > static_cast<unsigned int>(request->unk4))
            {
                if (!(*static_cast<PRCInstalledContent **>(entries.At(request->unk4)))->a78.Get())
                {
                    content->MarkStatusDirty();
                }
                (*static_cast<PRCInstalledContent **>(entries.At(request->unk4)))->a78.Set(true);
                name = *(*static_cast<PRCInstalledContent **>(entries.At(request->unk4)))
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
    typedef bool (PRCGUIShared::*Callback)(const SetOfferSeenMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_SetOfferSeenMessage;
}

// FUNCTION: 0x004B43C0
void PRCGUIShared::RegisterHandler_SetOfferSeenMessage()
{
    RegisterPRCHandler<SetOfferSeenHandler>(reinterpret_cast<MessageRegistry *>(this),
                                            SetOfferSeenMessage::GetType::s_guard, SetOfferSeenMessage::s_classInfo);
}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, SetAddInSeenMessage, &PRCGUIShared::HandleMessage>
    SetAddInSeenHandler;

template <> inline SetAddInSeenHandler::MemberFunctionMessageHandler()
{
    typedef bool (PRCGUIShared::*Callback)(const SetAddInSeenMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_SetAddInSeenMessage;
}

// FUNCTION: 0x004B4420
void PRCGUIShared::RegisterHandler_SetAddInSeenMessage()
{
    RegisterPRCHandler<SetAddInSeenHandler>(reinterpret_cast<MessageRegistry *>(this),
                                            SetAddInSeenMessage::GetType::s_guard, SetAddInSeenMessage::s_classInfo);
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
    typedef bool (PRCGUIShared::*Callback)(const BuyDownloadMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &PRCGUIShared::HandleMessage_BuyDownloadMessage;
}

// FUNCTION: 0x004B46A0
void PRCGUIShared::RegisterHandler_BuyDownloadMessage()
{
    RegisterPRCHandler<BuyDownloadHandler>(reinterpret_cast<MessageRegistry *>(this),
                                           BuyDownloadMessage::GetType::s_guard, BuyDownloadMessage::s_classInfo);
}

// FUNCTION: 0x004B4DC0
void PRCGUIShared::RegisterMessageHandlers()
{
    // The registration methods receive the registry in ECX.
    PRCGUIShared *self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_RefreshBalanceAndEntitlementsMessage();
    self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_BuyDownloadMessage();
    self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_InstallContentMessage();
    self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_DisplayInformationDialogMessage();
    self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_RetryDownloadOrInstallMessage();
    self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_OpenTechnicalHelpMessage();
    self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_SetOfferSeenMessage();
    self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_SetAddInSeenMessage();
    self = reinterpret_cast<PRCGUIShared *>(MessageRegistry::Get());
    self->RegisterHandler_UpdateGameMessage();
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
