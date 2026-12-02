#include "GUI/GUIBookback.h"
#include "MessageRegistry.h"
#include "CClientExoApp.h"
#include "ScreenFade.h"
#include "IGUISystem.h"
#include "WorldMap.h"
#include "ShowBookContentsMessage.h"
#include "ShowBookFrontMessage.h"
#include "HideBookFrontMessage.h"
#include "HideBookBackMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/MessageFactoryRegistry.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIBookback::s_classInfo = {-1, 0};

template <> void MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<HideBookFrontMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<HideBookBackMessage>(const ECBase::ECString &);

// FUNCTION: 0x00716A00
void GUI::GUIBookback::SetShowBlack(bool show)
{
    attr0D0.Set(show);
}

// FUNCTION: 0x00716A20
void GUI::GUIBookback::SetShowContents(bool show)
{
    attr0C0.Set(show);
}

// FUNCTION: 0x00716A40
bool GUI::GUIBookback::HandleMessage_ShowBookContentsMessage(const ShowBookContentsMessage &)
{
    SetShowContents(true);
    return true;
}

// FUNCTION: 0x00717090
void GUI::GUIBookback::Close()
{
    GUIScene::Close();
    g_clientExoApp->screenFade->SetBlurState(2);
    attr0C0.Set(false);
}

// FUNCTION: 0x007170C0
bool GUI::GUIBookback::HandleMessage_ShowBookFrontMessage(const ShowBookFrontMessage &)
{
    WorldMap *worldMap = g_clientExoApp->GetWorldMap();
    // The shared declaration omits the travel state returned in EAX.
    typedef int (WorldMap::*GetTravelState)();
    if (worldMap && (worldMap->*reinterpret_cast<GetTravelState>(&WorldMap::GetTravelState))() == 2)
    {
        return true;
    }
    g_clientExoApp->guiSystem->ShowScene(0x3c);
    return true;
}

// FUNCTION: 0x00717100
bool GUI::GUIBookback::HandleMessage_HideBookFrontMessage(const HideBookFrontMessage &)
{
    g_clientExoApp->guiSystem->CloseScene(0x3c);
    return true;
}

// FUNCTION: 0x00717120
bool GUI::GUIBookback::HandleMessage_HideBookBackMessage(const HideBookBackMessage &)
{
    if (!g_clientExoApp->guiSystem->GetShowBookBack())
        g_clientExoApp->guiSystem->CloseScene(0x3b);
    return true;
}

// FUNCTION: 0x00717150
GUI::GUIBookback::~GUIBookback()
{
}

// FUNCTION: 0x00717210
Messages::ClassInfo *GUI::GUIBookback::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00717240
GUI::GUIBookback::GUIBookback(const GUIBookback &other)
    : GUI::GUIScene(other), attr0C0(other.attr0C0), attr0D0(other.attr0D0)
{
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookBackMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    BookBackHandler;
template <> inline BookBackHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIBookback::*Callback)(const HideBookBackMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIBookback::HandleMessage_HideBookBackMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, ShowBookContentsMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    ShowBookContentsMessageHandler;
template <> inline ShowBookContentsMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIBookback::*Callback)(const ShowBookContentsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIBookback::HandleMessage_ShowBookContentsMessage;
}

// FUNCTION: 0x007172A0
void GUI::GUIBookback::RegisterHandler_ShowBookContentsMessage()
{
    ShowBookContentsMessageHandler *h = new ShowBookContentsMessageHandler;
    if ((ShowBookContentsMessage::GetType::s_guard & 1) == 0)
    {
        ShowBookContentsMessage::GetType::s_guard |= 1;
        ShowBookContentsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    Messages::ClassInfo *info = StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)info, (unsigned int *)&ShowBookContentsMessage::s_classInfo, (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, ShowBookFrontMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    ShowBookFrontMessageHandler;
template <> inline ShowBookFrontMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIBookback::*Callback)(const ShowBookFrontMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIBookback::HandleMessage_ShowBookFrontMessage;
}

// FUNCTION: 0x00717320
void GUI::GUIBookback::RegisterHandler_ShowBookFrontMessage()
{
    ShowBookFrontMessageHandler *h = new ShowBookFrontMessageHandler;
    if ((ShowBookFrontMessage::GetType::s_guard & 1) == 0)
    {
        ShowBookFrontMessage::GetType::s_guard |= 1;
        ShowBookFrontMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    Messages::ClassInfo *info = StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)info, (unsigned int *)&ShowBookFrontMessage::s_classInfo, (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookFrontMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    HideBookFrontMessageHandler;
template <> inline HideBookFrontMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIBookback::*Callback)(const HideBookFrontMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIBookback::HandleMessage_HideBookFrontMessage;
}

// FUNCTION: 0x007173A0
void GUI::GUIBookback::RegisterHandler_HideBookFrontMessage()
{
    HideBookFrontMessageHandler *h = new HideBookFrontMessageHandler;
    if ((HideBookFrontMessage::GetType::s_guard & 1) == 0)
    {
        HideBookFrontMessage::GetType::s_guard |= 1;
        HideBookFrontMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    Messages::ClassInfo *info = StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)info, (unsigned int *)&HideBookFrontMessage::s_classInfo, (unsigned int)h);
}

// FUNCTION: 0x00717420
void GUI::GUIBookback::RegisterHandler_HideBookBackMessage()
{
    BookBackHandler *h = new BookBackHandler;
    if ((HideBookBackMessage::GetType::s_guard & 1) == 0)
    {
        HideBookBackMessage::GetType::s_guard |= 1;
        HideBookBackMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    Messages::ClassInfo *info = StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)info, (unsigned int *)&HideBookBackMessage::s_classInfo, (unsigned int)h);
}

// FUNCTION: 0x007174A0
SmartData::SmartObject *GUI::GUIBookback::Clone()
{
    return new GUIBookback(*this);
}

// FUNCTION: 0x00717530
void GUI::GUIBookback::RegisterMessageHandlers()
{
    GUIBookback *self = (GUIBookback *)MessageRegistry::Get();
    self->RegisterHandler_ShowBookContentsMessage();
    self = (GUIBookback *)MessageRegistry::Get();
    self->RegisterHandler_ShowBookFrontMessage();
    self = (GUIBookback *)MessageRegistry::Get();
    self->RegisterHandler_HideBookFrontMessage();
    self = (GUIBookback *)MessageRegistry::Get();
    self->RegisterHandler_HideBookBackMessage();
}

#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x00717560
int GUI::GUIBookback::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIBookback::RegisterMessageHandlers();
    }
}
#pragma warning(pop)

// FUNCTION: 0x007178B0
GUI::GUIBookback::GUIBookback() : GUIScene(L"BookBack", L"BookBack", 2, 0, 0), attr0C0(false), attr0D0(false)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIBookback", this);
    AddNamedMember(L"ShowContents", &attr0C0);
    AddNamedMember(L"ShowBlack", &attr0D0);
    MessageFactoryRegistry::Get()->RegisterText<ShowBookContentsMessage>(L"ShowBookContentsMessage");
    MessageFactoryRegistry::Get()->RegisterText<ShowBookFrontMessage>(L"ShowBookFrontMessage");
    MessageFactoryRegistry::Get()->RegisterText<HideBookFrontMessage>(L"HideBookFrontMessage");
    MessageFactoryRegistry::Get()->RegisterText<HideBookBackMessage>(L"HideBookBackMessage");
}
