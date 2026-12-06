#include "PCH/GUIPCH.h"
#include "GUI/GUIPurchaseConfirm.h"
#include "CClientExoApp.h"
#include "CancelPurchaseMessage.h"
#include "ConfirmPurchaseMessage.h"
#include "ContentManager.h"
#include "EclipseGame.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "OfferManager.h"
#include "OnlineFeatures.h"
#include "SmartData/TokenManager.h"

inline Messages::Private::MessageHandler::MessageHandler()
{
}

template <>
int SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::Get() const;

Messages::ClassInfo GUI::GUIPurchaseConfirm::s_classInfo = {-1, 0};

Messages::ClassInfo ConfirmPurchaseMessage::s_classInfo = {-1, 0};

unsigned int ConfirmPurchaseMessage::GetType::s_guard;

Messages::ClassInfo CancelPurchaseMessage::s_classInfo = {-1, 0};

unsigned int CancelPurchaseMessage::GetType::s_guard;

// FUNCTION: 0x00724610
GUI::GUIPurchaseConfirm::~GUIPurchaseConfirm()
{
}

// From src/Messaging/0x00724630_ConfirmPurchaseMessage_Create.cpp
// FUNCTION: 0x00724630
ConfirmPurchaseMessage *ConfirmPurchaseMessage::Create()
{
    return new ConfirmPurchaseMessage();
}

// From src/Messaging/0x00724690_CancelPurchaseMessage_Create.cpp
// FUNCTION: 0x00724690
Messages::Message *CancelPurchaseMessage::Create()
{
    return new CancelPurchaseMessage();
}

// FUNCTION: 0x00724720
void *ConfirmPurchaseMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00724750_ConfirmPurchaseMessage_Clone.cpp
// FUNCTION: 0x00724750
void *ConfirmPurchaseMessage::Clone()
{
    return new ConfirmPurchaseMessage(*this);
}

// From src/Messaging/0x007247C0_ConfirmPurchaseMessage_InitType.cpp
// FUNCTION: 0x007247C0
void ConfirmPurchaseMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007247E0_ConfirmPurchaseMessage_GetName.cpp
// FUNCTION: 0x007247E0
void *ConfirmPurchaseMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"ConfirmPurchaseMessage");
    return &s_name;
}

// FUNCTION: 0x00724850
void *CancelPurchaseMessage::GetType()
{
    if ((CancelPurchaseMessage::GetType::s_guard & 1) == 0)
    {
        CancelPurchaseMessage::GetType::s_guard = CancelPurchaseMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00724880_CancelPurchaseMessage_Clone.cpp
// FUNCTION: 0x00724880
void *CancelPurchaseMessage::Clone()
{
    return new CancelPurchaseMessage(*this);
}

// From src/Messaging/0x007248F0_CancelPurchaseMessage_InitType.cpp
// FUNCTION: 0x007248F0
void CancelPurchaseMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00724910_CancelPurchaseMessage_GetName.cpp
// FUNCTION: 0x00724910
void *CancelPurchaseMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelPurchaseMessage");
    return &s_name;
}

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
    SetHandlerFn(&GUI::GUIPurchaseConfirm::HandleMessage_ConfirmPurchaseMessage);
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
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &ConfirmPurchaseMessage::s_classInfo, handler);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, CancelPurchaseMessage,
                                                        &GUI::GUIPurchaseConfirm::HandleMessage>
    CancelPurchaseHandler;

template <> inline CancelPurchaseHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPurchaseConfirm::HandleMessage_CancelPurchaseMessage);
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
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CancelPurchaseMessage::s_classInfo, handler);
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
// FUNCTION: 0x00724C90
void GUI::GUIPurchaseConfirm::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIPurchaseConfirm::RegisterMessageHandlers();
    }
}

static __forceinline void RegisterPurchaseConfirmToken(const ECBase::ECString &name, GUI::GUIPurchaseConfirm *scene)
{
    SmartData::TokenManager::Get()->RegisterToken(name, scene);
}

// FUNCTION: 0x00724CE0 MessageFactoryRegistry::RegisterText<ConfirmPurchaseMessage>
// FUNCTION: 0x00724DA0 MessageFactoryRegistry::RegisterText<CancelPurchaseMessage>

// FUNCTION: 0x00724E60
GUI::GUIPurchaseConfirm::GUIPurchaseConfirm() : GUIScene(L"PurchaseConfirm", L"PurchaseConfirm", 6, 0, 0x20)
{
    RegisterPurchaseConfirmToken(L"PurchaseConfirm", this);
    MessageFactoryRegistry::Get()->RegisterText<ConfirmPurchaseMessage>(L"ConfirmPurchaseMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelPurchaseMessage>(L"CancelPurchaseMessage");
}
