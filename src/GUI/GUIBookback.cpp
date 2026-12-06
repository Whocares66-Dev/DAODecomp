// The original translation unit of the object 0x007169D0..0x00717BA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/DragonAgeGUISystem.h"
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

Messages::ClassInfo ShowBookContentsMessage::s_classInfo = {-1, 0};

unsigned int ShowBookContentsMessage::GetType::s_guard;

Messages::ClassInfo ShowBookFrontMessage::s_classInfo = {-1, 0};

unsigned int ShowBookFrontMessage::GetType::s_guard;

Messages::ClassInfo HideBookFrontMessage::s_classInfo = {-1, 0};

unsigned int HideBookFrontMessage::GetType::s_guard;

Messages::ClassInfo HideBookBackMessage::s_classInfo = {-1, 0};

unsigned int HideBookBackMessage::GetType::s_guard;

// From src/GUI/0x007169D0_GUI_GUIBookback_OnShow.cpp
// FUNCTION: 0x007169D0
void GUI::GUIBookback::OnShow()
{
    if (!shown)
    {
        GUIScene::OnShow();
        attr0C0.Set(false);
    }
}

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

// From src/Messaging/0x00716A50_ShowBookContentsMessage_Create.cpp
// FUNCTION: 0x00716A50
Messages::Message *ShowBookContentsMessage::Create()
{
    return new ShowBookContentsMessage();
}

// From src/Messaging/0x00716AB0_ShowBookFrontMessage_Create.cpp
// FUNCTION: 0x00716AB0
void *ShowBookFrontMessage::Create()
{
    return new ShowBookFrontMessage();
}

// From src/Messaging/0x00716B10_HideBookFrontMessage_Create.cpp
// FUNCTION: 0x00716B10
void *HideBookFrontMessage::Create()
{
    return new HideBookFrontMessage();
}

// From src/Messaging/0x00716B70_HideBookBackMessage_Create.cpp
// FUNCTION: 0x00716B70
Messages::Message *HideBookBackMessage::Create()
{
    return new HideBookBackMessage();
}

// From src/Messaging/0x00716BD0_ShowBookContentsMessage_GetType.cpp
// FUNCTION: 0x00716BD0
void *ShowBookContentsMessage::GetType()
{
    if ((ShowBookContentsMessage::GetType::s_guard & 1) == 0)
    {
        ShowBookContentsMessage::GetType::s_guard = ShowBookContentsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716C00_ShowBookContentsMessage_Clone.cpp
// FUNCTION: 0x00716C00
void *ShowBookContentsMessage::Clone()
{
    return new ShowBookContentsMessage(*this);
}

// From src/Messaging/0x00716C70_ShowBookContentsMessage_InitType.cpp
// FUNCTION: 0x00716C70
void ShowBookContentsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00716C90_ShowBookContentsMessage_GetName.cpp
// FUNCTION: 0x00716C90
void *ShowBookContentsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowBookContentsMessage");
    return &s_name;
}

// From src/Messaging/0x00716D00_ShowBookFrontMessage_GetType.cpp
// FUNCTION: 0x00716D00
void *ShowBookFrontMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716D30_ShowBookFrontMessage_Clone.cpp
// FUNCTION: 0x00716D30
void *ShowBookFrontMessage::Clone()
{
    return new ShowBookFrontMessage(*this);
}

// From src/Messaging/0x00716DA0_ShowBookFrontMessage_InitType.cpp
// FUNCTION: 0x00716DA0
void ShowBookFrontMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00716DC0_ShowBookFrontMessage_GetName.cpp
// FUNCTION: 0x00716DC0
void *ShowBookFrontMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowBookFrontMessage");
    return &s_name;
}

// From src/Messaging/0x00716E30_HideBookFrontMessage_GetType.cpp
// FUNCTION: 0x00716E30
void *HideBookFrontMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716E60_HideBookFrontMessage_Clone.cpp
// FUNCTION: 0x00716E60
void *HideBookFrontMessage::Clone()
{
    return new HideBookFrontMessage(*this);
}

// From src/Messaging/0x00716ED0_HideBookFrontMessage_InitType.cpp
// FUNCTION: 0x00716ED0
void HideBookFrontMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00716EF0_HideBookFrontMessage_GetName.cpp
// FUNCTION: 0x00716EF0
void *HideBookFrontMessage::GetName()
{
    static ECBase::ECString s_name(L"HideBookFrontMessage");
    return &s_name;
}

// From src/Messaging/0x00716F60_HideBookBackMessage_GetType.cpp
// FUNCTION: 0x00716F60
void *HideBookBackMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716F90_HideBookBackMessage_Clone.cpp
// FUNCTION: 0x00716F90
void *HideBookBackMessage::Clone()
{
    return new HideBookBackMessage(*this);
}

// From src/Messaging/0x00717000_HideBookBackMessage_InitType.cpp
// FUNCTION: 0x00717000
void HideBookBackMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00717020_HideBookBackMessage_GetName.cpp
// FUNCTION: 0x00717020
void *HideBookBackMessage::GetName()
{
    static ECBase::ECString s_name(L"HideBookBackMessage");
    return &s_name;
}

inline Messages::Private::MessageHandler::MessageHandler()
{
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
    if (worldMap && worldMap->GetTravelState() == 2)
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

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, ShowBookContentsMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    ShowBookContentsMessageHandler;

template <> inline ShowBookContentsMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIBookback::HandleMessage_ShowBookContentsMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, ShowBookFrontMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    ShowBookFrontMessageHandler;

template <> inline ShowBookFrontMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIBookback::HandleMessage_ShowBookFrontMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookFrontMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    HideBookFrontMessageHandler;

template <> inline HideBookFrontMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIBookback::HandleMessage_HideBookFrontMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookBackMessage,
                                                        &GUI::GUIBookback::HandleMessage>
    BookBackHandler;

template <> inline BookBackHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIBookback::HandleMessage_HideBookBackMessage);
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
    ((MessageRegistry *)this)->Register(info, &ShowBookContentsMessage::s_classInfo, h);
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
    ((MessageRegistry *)this)->Register(info, &ShowBookFrontMessage::s_classInfo, h);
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
    ((MessageRegistry *)this)->Register(info, &HideBookFrontMessage::s_classInfo, h);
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
    ((MessageRegistry *)this)->Register(info, &HideBookBackMessage::s_classInfo, h);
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

// FUNCTION: 0x00717560
void GUI::GUIBookback::RegisterClass()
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

// FUNCTION: 0x007175B0 MessageFactoryRegistry::RegisterText<ShowBookContentsMessage>

// FUNCTION: 0x00717670 MessageFactoryRegistry::RegisterText<ShowBookFrontMessage>

// FUNCTION: 0x00717730 MessageFactoryRegistry::RegisterText<HideBookFrontMessage>

// FUNCTION: 0x007177F0 MessageFactoryRegistry::RegisterText<HideBookBackMessage>
