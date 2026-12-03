// The original translation unit of the object 0x00723540..0x00724630 (tools/tu_map.py), functions in exe order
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

#include "GUI/GUIPurchaseConfirm.h"
#include "CancelPurchaseMessage.h"
#include "ConfirmPurchaseMessage.h"
#include "IGUISystem.h"
#include "OfferManager.h"
#include <string.h>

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

// FUNCTION: 0x00723540
Messages::ClassInfo *GUI::GUIContentManager::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00723590
void GUI::GUIContentManager::RefreshData()
{
    if (EclipseGame::Get() != 0)
    {
        EclipseGame *game = EclipseGame::Get();
        OnlineFeatures *online = game->GetOnlineFeatures();
        ContentManager *cm = online->contentManager;
        if (cm != 0)
        {
            cm->Refresh(1, 1);
        }
    }
}

// FUNCTION: 0x007235C0
bool GUI::GUIContentManager::HandleMessage_AddInEnableMessage(const ::AddInEnableMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *cm = online->contentManager;
        if (cm != 0)
        {
            unsigned int id = ((GUIContentManager *)cm)->ContentIdAt(message.contentIndex);
            if (id != 0)
            {
                if (EclipseGame::Get() != 0)
                {
                    if (EclipseGame::Get()->GetAddInManager()->HasPrerequisites(
                            *(const ECBase::ECString *)((Stub *)(id + 0xd0))->GetAddress_0xC()))
                    {
                        PopupData popup;
                        ECBase::ECString command(L"PRCContentManager.GUIPRCDialogResult 1 ");
                        command.append((unsigned long)message.contentIndex);
                        popup.first.SetStringId(0x590bc);
                        *(unsigned char *)&popup.pad138 = 0;
                        popup.locs28[0].SetStringId(0x4f76c);
                        popup.slots[0].Assign(L"PRCContentManager.GUIPRCDialogResult");
                        popup.locs28[1].SetStringId(0x590bd);
                        popup.slots[1] = command;
                        GUI::DragonAgeGUISystem *gui =
                            reinterpret_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
                        if (gui != 0)
                        {
                            gui->ShowPopup(&popup);
                        }
                        return true;
                    }
                }
                EclipseGame::Get()->GetAddInManager()->EnableAddIn(
                    *(const ECBase::ECString *)((Stub *)(id + 0xf8))->GetAddress_0xC(), true, false);
                EclipseGame::Get()->GetAddInManager()->MarkAddInsXmlDirty();
                RefreshData();
                cm->MarkStatusDirty();
            }
        }
    }
    return true;
}

// FUNCTION: 0x007237C0
bool GUI::GUIContentManager::HandleMessage_AddInDisableMessage(const ::AddInDisableMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager *cm = online->contentManager;
        if (cm != 0)
        {
            unsigned int id = ((GUIContentManager *)cm)->ContentIdAt(message.contentIndex);
            if (id != 0)
            {
                if (EclipseGame::Get() != 0)
                {
                    if (EclipseGame::Get()->GetAddInManager()->HasPrerequisites(
                            *(const ECBase::ECString *)((Stub *)(id + 0xd0))->GetAddress_0xC()))
                    {
                        PopupData popup;
                        ECBase::ECString command(L"PRCContentManager.GUIPRCDialogResult 2 ");
                        command.append((unsigned long)message.contentIndex);
                        popup.first.SetStringId(0x590be);
                        *(unsigned char *)&popup.pad138 = 0;
                        popup.locs28[0].SetStringId(0x4f76c);
                        popup.slots[0].Assign(L"PRCContentManager.GUIPRCDialogResult");
                        popup.locs28[1].SetStringId(0x590bd);
                        popup.slots[1] = command;
                        GUI::DragonAgeGUISystem *gui =
                            reinterpret_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
                        if (gui != 0)
                        {
                            gui->ShowPopup(&popup);
                        }
                        return true;
                    }
                }
                EclipseGame::Get()->GetAddInManager()->Disable(
                    *(const ECBase::ECString *)((Stub *)(id + 0xf8))->GetAddress_0xC(), true, false);
                EclipseGame::Get()->GetAddInManager()->MarkAddInsXmlDirty();
                RefreshData();
                cm->MarkStatusDirty();
            }
        }
    }
    return true;
}

// FUNCTION: 0x007239C0
bool GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage(const ::GUIPRCDialogResultMessage &message)
{
    void *sys = g_clientExoApp->guiSystem;
    if (sys != 0)
    {
        GUI::DialogBoxClosedMessage closed;
        Messages::Send(&closed, sys);
    }
    unsigned int id = 0;
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        if (online->contentManager != 0)
        {
            id = ((GUIContentManager *)online->contentManager)->ContentIdAt(message.contentIndex);
        }
    }
    int choice = message.dialogChoice;
    if (choice > 0 && id != 0)
    {
        choice = choice - 1;
        if (choice != 0)
        {
            choice = choice - 1;
            if (choice == 0)
            {
                EclipseGame::Get()->GetAddInManager()->Disable(
                    *(const ECBase::ECString *)((Stub *)(id + 0xd0))->GetAddress_0xC(), 1, (unsigned char)choice);
            }
        }
        else
        {
            EclipseGame::Get()->GetAddInManager()->EnableAddIn(
                *(const ECBase::ECString *)((Stub *)(id + 0xd0))->GetAddress_0xC(), 1, 0);
        }
        EclipseGame::Get()->GetAddInManager()->MarkAddInsXmlDirty();
        RefreshData();
    }
    return true;
}

// FUNCTION: 0x00723AF0
bool GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage(const ::GoToRedeemCodeMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        GUIContentManager *cm = (GUIContentManager *)online->contentManager;
        if (cm != 0)
        {
            cm->OpenRedeemCodePage();
        }
    }
    return true;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDetailsMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723B20;

template <> inline Handler_0x00723B20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInDetailsMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInDetailsMessage;
}

// FUNCTION: 0x00723B20
void GUI::GUIContentManager::RegisterHandler_AddInDetailsMessage()
{
    Handler_0x00723B20 *h = new Handler_0x00723B20;
    if ((AddInDetailsMessage::GetType::s_guard & 1) == 0)
    {
        AddInDetailsMessage::GetType::s_guard |= 1;
        AddInDetailsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&AddInDetailsMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInEnableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723BA0;

template <> inline Handler_0x00723BA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInEnableMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInEnableMessage;
}

// FUNCTION: 0x00723BA0
void GUI::GUIContentManager::RegisterHandler_AddInEnableMessage()
{
    Handler_0x00723BA0 *h = new Handler_0x00723BA0;
    if ((AddInEnableMessage::GetType::s_guard & 1) == 0)
    {
        AddInEnableMessage::GetType::s_guard |= 1;
        AddInEnableMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&AddInEnableMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDisableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723C20;

template <> inline Handler_0x00723C20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInDisableMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInDisableMessage;
}

// FUNCTION: 0x00723C20
void GUI::GUIContentManager::RegisterHandler_AddInDisableMessage()
{
    Handler_0x00723C20 *h = new Handler_0x00723C20;
    if ((AddInDisableMessage::GetType::s_guard & 1) == 0)
    {
        AddInDisableMessage::GetType::s_guard |= 1;
        AddInDisableMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&AddInDisableMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInStatusMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723CA0;

template <> inline Handler_0x00723CA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInStatusMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInStatusMessage;
}

// FUNCTION: 0x00723CA0
void GUI::GUIContentManager::RegisterHandler_AddInStatusMessage()
{
    Handler_0x00723CA0 *h = new Handler_0x00723CA0;
    if ((AddInStatusMessage::GetType::s_guard & 1) == 0)
    {
        AddInStatusMessage::GetType::s_guard |= 1;
        AddInStatusMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&AddInStatusMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GoToRedeemCodeMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723D20;

template <> inline Handler_0x00723D20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::GoToRedeemCodeMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage;
}

// FUNCTION: 0x00723D20
void GUI::GUIContentManager::RegisterHandler_GoToRedeemCodeMessage()
{
    Handler_0x00723D20 *h = new Handler_0x00723D20;
    if ((GoToRedeemCodeMessage::GetType::s_guard & 1) == 0)
    {
        GoToRedeemCodeMessage::GetType::s_guard |= 1;
        GoToRedeemCodeMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&GoToRedeemCodeMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GUIPRCDialogResultMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723DA0;

template <> inline Handler_0x00723DA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::GUIPRCDialogResultMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage;
}

// FUNCTION: 0x00723DA0
void GUI::GUIContentManager::RegisterHandler_GUIPRCDialogResultMessage()
{
    Handler_0x00723DA0 *h = new Handler_0x00723DA0;
    if ((GUIPRCDialogResultMessage::GetType::s_guard & 1) == 0)
    {
        GUIPRCDialogResultMessage::GetType::s_guard |= 1;
        GUIPRCDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&GUIPRCDialogResultMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00723E20
SmartData::SmartObject *GUI::GUIContentManager::Clone()
{
    return new GUIContentManager(*this);
}

// FUNCTION: 0x00723EA0
void GUI::GUIContentManager::RegisterMessageHandlers()
{
    GUIContentManager *self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_AddInDetailsMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_AddInEnableMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_AddInDisableMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_AddInStatusMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_GoToRedeemCodeMessage();
    self = (GUIContentManager *)MessageRegistry::Get();
    self->RegisterHandler_GUIPRCDialogResultMessage();
}

#pragma warning(disable : 4716)

// FUNCTION: 0x00723EF0
int GUI::GUIContentManager::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIContentManager::RegisterMessageHandlers();
    }
} // HACK(0x00723EF0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x007243C0
GUI::GUIContentManager::GUIContentManager() : GUIScene(L"PRCContentManager", L"PRCContentManager", 5, 0, 0x20)
{
    SmartData::TokenManager::Get()->RegisterToken(L"PRCContentManager", this);
    MessageFactoryRegistry::Get()->RegisterText<AddInEnableMessage>(L"AddInEnableMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInDisableMessage>(L"AddInDisableMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInDetailsMessage>(L"AddInDetailsMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInStatusMessage>(L"AddInStatusMessage");
    MessageFactoryRegistry::Get()->RegisterText<GoToRedeemCodeMessage>(L"GoToRedeemCodeMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUIPRCDialogResultMessage>(L"GUIPRCDialogResultMessage");
}

// FUNCTION: 0x00724610
GUI::GUIPurchaseConfirm::~GUIPurchaseConfirm()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, ConfirmPurchaseMessage,
                                                        &GUI::GUIPurchaseConfirm::HandleMessage>
    ConfirmPurchaseHandler;

template <> inline ConfirmPurchaseHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIPurchaseConfirm::*Callback)(const ConfirmPurchaseMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIPurchaseConfirm::HandleMessage_ConfirmPurchaseMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, CancelPurchaseMessage,
                                                        &GUI::GUIPurchaseConfirm::HandleMessage>
    CancelPurchaseHandler;

template <> inline CancelPurchaseHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIPurchaseConfirm::*Callback)(const CancelPurchaseMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIPurchaseConfirm::HandleMessage_CancelPurchaseMessage;
}

// The executable leaves eax as is when already registered and otherwise
// tail-calls the handlers.
#pragma warning(push)
#pragma warning(pop)

static __forceinline void RegisterPurchaseConfirmToken(const ECBase::ECString &name, GUI::GUIPurchaseConfirm *scene)
{
    SmartData::TokenManager::Get()->RegisterToken(name, scene);
}
