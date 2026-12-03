#include "GUI/GUIPurchaseConfirm.h"
#include "CClientExoApp.h"
#include "CancelPurchaseMessage.h"
#include "ConfirmPurchaseMessage.h"
#include "ContentManager.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "OfferManager.h"
#include "OnlineFeatures.h"
#include "SmartData/TokenManager.h"
#include <string.h>

inline Messages::Private::MessageHandler::MessageHandler()
{
}

Messages::ClassInfo GUI::GUIPurchaseConfirm::s_classInfo = {-1, 0};

// FUNCTION: 0x00724980
Messages::ClassInfo *GUI::GUIPurchaseConfirm::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x007249D0
void GUI::GUIPurchaseConfirm::OnShow()
{
    if (EclipseGame::Get() && EclipseGame::Get()->GetOnlineFeatures()->offerMgr &&
        EclipseGame::Get()->GetOnlineFeatures()->contentManager &&
        EclipseGame::Get()->GetOnlineFeatures()->contentManager->field_0x18C.Get() != -3)
    {
        EclipseGame::Get()->GetOnlineFeatures()->offerMgr->RequestWalletBalance();
    }
    GUIScene::OnShow();
}

// FUNCTION: 0x00724A50
bool GUI::GUIPurchaseConfirm::HandleMessage_ConfirmPurchaseMessage(const ::ConfirmPurchaseMessage &)
{
    bool result = false;
    if (EclipseGame::Get())
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        if (online->contentManager)
        {
            result = online->contentManager->ConfirmPurchase();
        }
    }
    if (g_clientExoApp)
    {
        IGUISystem *system = g_clientExoApp->GetGUISystem();
        if (system)
        {
            system->CloseScene(0x32);
        }
    }
    return result;
}

// FUNCTION: 0x00724AA0
bool GUI::GUIPurchaseConfirm::HandleMessage_CancelPurchaseMessage(const ::CancelPurchaseMessage &)
{
    if (g_clientExoApp)
    {
        IGUISystem *system = g_clientExoApp->GetGUISystem();
        if (system)
        {
            system->CloseScene(0x32);
        }
    }
    if (EclipseGame::Get())
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        if (online->contentManager)
        {
            online->contentManager->ClearPurchaseList();
        }
    }
    return true;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, ConfirmPurchaseMessage,
                                                        &GUI::GUIPurchaseConfirm::HandleMessage>
    ConfirmPurchaseHandler;

template <> inline ConfirmPurchaseHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIPurchaseConfirm::*Callback)(const ConfirmPurchaseMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIPurchaseConfirm::HandleMessage_ConfirmPurchaseMessage;
}

// FUNCTION: 0x00724AF0
void GUI::GUIPurchaseConfirm::RegisterHandler_ConfirmPurchaseMessage()
{
    ConfirmPurchaseHandler *handler = new ConfirmPurchaseHandler;
    if ((ConfirmPurchaseMessage::GetType::s_guard & 1) == 0)
    {
        ConfirmPurchaseMessage::GetType::s_guard |= 1;
        ConfirmPurchaseMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&ConfirmPurchaseMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, CancelPurchaseMessage,
                                                        &GUI::GUIPurchaseConfirm::HandleMessage>
    CancelPurchaseHandler;

template <> inline CancelPurchaseHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIPurchaseConfirm::*Callback)(const CancelPurchaseMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIPurchaseConfirm::HandleMessage_CancelPurchaseMessage;
}

// FUNCTION: 0x00724B70
void GUI::GUIPurchaseConfirm::RegisterHandler_CancelPurchaseMessage()
{
    CancelPurchaseHandler *handler = new CancelPurchaseHandler;
    if ((CancelPurchaseMessage::GetType::s_guard & 1) == 0)
    {
        CancelPurchaseMessage::GetType::s_guard |= 1;
        CancelPurchaseMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CancelPurchaseMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00724BF0
SmartData::SmartObject *GUI::GUIPurchaseConfirm::Clone()
{
    return new GUIPurchaseConfirm(*this);
}

// FUNCTION: 0x00724C70
void GUI::GUIPurchaseConfirm::RegisterMessageHandlers()
{
    GUIPurchaseConfirm *self = reinterpret_cast<GUIPurchaseConfirm *>(MessageRegistry::Get());
    self->RegisterHandler_ConfirmPurchaseMessage();
    self = reinterpret_cast<GUIPurchaseConfirm *>(MessageRegistry::Get());
    self->RegisterHandler_CancelPurchaseMessage();
}

// The executable leaves eax as is when already registered and otherwise
// tail-calls the handlers.
#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x00724C90
int GUI::GUIPurchaseConfirm::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIPurchaseConfirm::RegisterMessageHandlers();
    }
} // HACK(0x00724C90): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

static __forceinline void RegisterPurchaseConfirmToken(const ECBase::ECString &name, GUI::GUIPurchaseConfirm *scene)
{
    SmartData::TokenManager::Get()->RegisterToken(name, scene);
}

// FUNCTION: 0x00724E60
GUI::GUIPurchaseConfirm::GUIPurchaseConfirm() : GUIScene(L"PurchaseConfirm", L"PurchaseConfirm", 6, 0, 0x20)
{
    RegisterPurchaseConfirmToken(L"PurchaseConfirm", this);
    MessageFactoryRegistry::Get()->RegisterText<ConfirmPurchaseMessage>(L"ConfirmPurchaseMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelPurchaseMessage>(L"CancelPurchaseMessage");
}
